#include "EclipsedEngine/Application/Application.h"

#include <Windows.h>

using namespace Eclipse;

#ifdef _WIN32
#include <Windows.h>
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	int argc = __argc;
	char** argv = __argv;
#else
int main(int argc, char** argv)
{
#endif
	Application* app = CreateApplication(argc, argv);
	app->Run();
	delete app;
	return 0;
}