#pragma once
#include <chrono>

struct Timer{
	using Clock = std::chrono::steady_clock;
	using Second = std::chrono::duration<double>;
	std::chrono::time_point<Clock> m_beg{Clock::now()};
	void reset(){
		m_beg = Clock::now();
	}
	double elapsed() const{
		return std::chrono::duration_cast<Second>(Clock::now()-m_beg).count();
	}
};