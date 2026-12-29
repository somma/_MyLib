/**
 * @file    steady_timer.h
 * @brief   This class implements steady timer object.
 *
 * @author  Yonhgwhan, Roh (somma@somma.kr)
 * @date    2018/09/28 13:58 created.
 * @copyright (C)Somma, Inc. All rights reserved.
**/
#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atomic>
#include <exception>
#include <mutex>
#include <boost/asio.hpp>
#include <boost/asio/steady_timer.hpp>
#include <boost/bind/bind.hpp>
#include <boost/function.hpp>
#include <ppl.h>
#include <ppltasks.h>


//	SteadyTimer callback, false 를 리턴하면 타이머를 중지
typedef boost::function<bool(DWORD_PTR tag)> SteadyTimerCallback;

typedef class SteadyTimer
{
public:
	SteadyTimer():
		_running(false),
		_interval(0),
		_tag(0),
		_callback(0),
		_io_thread_id(0),
		_timer(_io_service)
	{
	}

	/// @remarks	콜백 안에서 stop() 을 불렀다면 그 stop() 은 자기 io 태스크를
	///			기다리지 못하고 돌아왔다. 그래서 다른 스레드에서 도는 소멸자는
	///			_running 과 상관없이 io 태스크가 끝나기를 기다린 뒤에 멤버
	///			(io_context, 타이머)를 지운다. 콜백(io 스레드) 안에서의 소멸은
	///			자기 태스크를 기다릴 수 없으므로 로그만 남긴다.
	~SteadyTimer()
	{
		stop();

		if (true != wait_timer_task())
		{
			log_err "SteadyTimer destroyed from its own callback; not waiting for the timer task." log_end;
		}
	}

	bool running() { return _running.load(); }

	bool start(_In_ uint32_t interval_by_sec,
			   _In_ DWORD_PTR tag,
			   _In_ SteadyTimerCallback callback)
	{
		if (true == _running.load())
		{
			_ASSERTE(!"called twice");
			return false;
		}

		_interval = interval_by_sec;
		_tag = tag;
		_callback = callback;
		_running.store(true);

		//
		//	타이머 객체 생성
		//
		_timer.expires_after(std::chrono::seconds(this->_interval));
		_timer.async_wait(boost::bind(&SteadyTimer::internal_callback,
									 this,
									 boost::asio::placeholders::error,
									 boost::ref(_timer)));

		//
		//	타이머 시작, io_service_run() 은 blocking call 이므로
		//	백그라운드 태스크를 만들어서 실행한다.
		//
		_timer_task = Concurrency::create_task([this]()->void {
			_io_thread_id.store(GetCurrentThreadId());
			try
			{
				_io_service.restart();
				_io_service.run();
			}
			catch (...)
			{
				_io_thread_id.store(0);
				throw;
			}
			_io_thread_id.store(0);
			log_info "returned" log_end;
		});
		_task_started = true;

		return true;
	}

	/// @brief	타이머를 멈춘다. 돌아올 때는 실행 중이거나 예약된 콜백이 없다.
	///			예외를 던지지 않는다.
	/// @remarks	재무장과 경합하지 않도록 _running 을 먼저 내리고 _lock 안에서
	///			취소한다. 틱은 같은 잠금 안에서 _running 을 보고 재무장하므로
	///			취소 뒤에 새 대기가 걸리지 않는다. _callback 은 io 태스크가
	///			끝난 뒤에만 지운다. 콜백 안에서 부르면 자기 태스크를 기다릴
	///			수 없으므로 취소만 하고 돌아온다(다른 스레드의 소멸자가 대신
	///			기다린다).
	void stop()
	{
		//	compare-exchange 로 한 호출자만 정지를 진행한다.
		bool expected = true;
		if (true != _running.compare_exchange_strong(expected, false))
		{
			return;
		}

		//
		//	타이머 취소
		//
		{
			std::lock_guard<std::mutex> lock(_lock);
			try
			{
				_timer.cancel();
			}
			catch (const std::exception& e)
			{
				log_err "timer cancel failed. ex=%s", e.what() log_end;
			}
		}

		if (true != wait_timer_task())
		{
			log_err "stop() called from the timer callback; not waiting for the timer task." log_end;
			return;
		}

		_interval = 0;
		_tag = 0;
		_callback = 0;
	}

private:
	/// @brief	io 태스크가 끝나기를 기다린다. 태스크를 만든 적이 없으면 바로
	///			돌아온다. 예외를 던지지 않는다.
	/// @return	io 스레드(콜백 안)에서 불려 기다리지 못했으면 false, 그 밖에는 true
	bool wait_timer_task()
	{
		if (true != _task_started)
		{
			return true;
		}

		if (GetCurrentThreadId() == _io_thread_id.load())
		{
			return false;
		}

		try
		{
			_timer_task.wait();
		}
		catch (const std::exception& e)
		{
			log_err "timer task ended with an exception. ex=%s", e.what() log_end;
		}
		catch (...)
		{
			log_err "timer task ended with an unknown exception." log_end;
		}
		return true;
	}

	void internal_callback(_In_ const boost::system::error_code& error,
						   _In_ boost::asio::steady_timer& timer)
	{
		if (0 == error.value())
		{
			//	stop() 이 시작됐으면 콜백을 부르지 않는다.
			if (true != _running.load())
			{
				return;
			}

			//
			//	callback 호출
			//
			_ASSERTE(true != _callback.empty());
			const bool keep_running = _callback(_tag);

			std::lock_guard<std::mutex> lock(_lock);
			if (true != keep_running)
			{
				//
				//	타이머 취소 요청 (걸린 대기가 없으므로 io 태스크가 끝난다)
				//
				log_dbg "timer stop requested." log_end;
			}
			else
			{
				if (true == _running.load())
				{
					//
					//	타이머 재 시작
					//
					timer.expires_after(std::chrono::seconds(this->_interval));
					timer.async_wait(boost::bind(&SteadyTimer::internal_callback,
												 this,
												 boost::asio::placeholders::error,
												 boost::ref(timer)));
				}
			}
		}
		else if (boost::asio::error::operation_aborted == error.value())
		{
			//
			//	timer 취소
			//
			log_dbg "timer stop requested." log_end;
		}
		else
		{
			std::lock_guard<std::mutex> lock(_lock);
			if (true == _running.load())
			{
				//	에러가 나도 running 상태일때만 타이머를 재시작한다.
				log_err "timer error, err=0x%08x", error.value() log_end;
				timer.expires_after(std::chrono::seconds(1));
				timer.async_wait(boost::bind(&SteadyTimer::internal_callback,
											 this,
											 boost::asio::placeholders::error,
											 boost::ref(timer)));
			}
		}
	}

private:
	std::atomic<bool> _running;
	uint32_t _interval;
	DWORD_PTR _tag;
	SteadyTimerCallback _callback;

	/// 틱의 재무장과 stop() 의 취소를 직렬화한다.
	std::mutex _lock;

	/// io 태스크를 돌리는 스레드 (돌지 않으면 0).
	std::atomic<DWORD> _io_thread_id;

	boost::asio::io_context _io_service;
	boost::asio::steady_timer _timer;
	concurrency::task<void> _timer_task;

	/// start() 가 _timer_task 를 만들었는지 (기본 생성된 태스크는 기다릴 수 없다).
	bool _task_started = false;
} *PSteadyTimer;



