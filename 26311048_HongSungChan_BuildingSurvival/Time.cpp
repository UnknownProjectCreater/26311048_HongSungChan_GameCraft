#include <Windows.h>
#include "Time.h"

using namespace std;

Time::Time()
{
	QueryPerformanceFrequency((LARGE_INTEGER*)&periodFrequency);

	QueryPerformanceCounter((LARGE_INTEGER*)&lastTime);

	m_timeScale = 1.0 / (double)periodFrequency.QuadPart;
}

int Time::Init()
{
	m_deltaTime = {};

	return 0;
}

int Time::Update()
{
	QueryPerformanceCounter((LARGE_INTEGER*)&currentTime);

	m_deltaTime = (double)(currentTime.QuadPart - lastTime.QuadPart) * m_timeScale;

	lastTime = currentTime;

	return 0;
}