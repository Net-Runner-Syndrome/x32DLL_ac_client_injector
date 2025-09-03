#include<iostream>
#include<Windows.h>

DWORD GetProcID(const char* procName)
{
	HWND Window = FindWindow(nullptr, "AssaultCube");
	DWORD ProcID{};
	GetWindowThreadProcessId(Window, &ProcID);

	return ProcID;
}
//To Remove Warnings, do a negotion check,a negation check, a negative... however it's spelt, do it.
int main()
{
	const char* dllPath = "E:\\Video Editor\\Green Eyes Hacking Videos\\AssaultCube\\DLL_Hijack_MainThread_ProcessAcID\\Debug\\DLL_Hijack_MainThread_ProcessAcID.dll";
	const char* procName = "ac_client.exe";

	DWORD procID = GetProcID(procName);
	HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, NULL, procID);

	void* dllPathBuffer = VirtualAllocEx(hProc, nullptr, strlen(dllPath), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	WriteProcessMemory(hProc, dllPathBuffer, dllPath, strlen(dllPath), nullptr);
	
	HANDLE hThread = CreateRemoteThread(hProc, NULL, NULL, (LPTHREAD_START_ROUTINE)LoadLibraryA, dllPathBuffer, NULL, nullptr);
	CloseHandle(hThread);
	CloseHandle(hProc);
	return 0;
}