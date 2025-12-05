#include <stdio.h>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

int main() {
	wprintf(L"Input PID: ");
	DWORD PID;
	scanf_s("%d", &PID);

	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, PID);
	if (hSnapshot == INVALID_HANDLE_VALUE) {
		printf("[-] CreateToolhelp32Snapshot() failed. Error: %ld\n", GetLastError());
		return EXIT_FAILURE;
	}

	THREADENTRY32 TE = { 0 };
	TE.dwSize = sizeof(THREADENTRY32);

	if (!Thread32First(hSnapshot, &TE)) {
		wprintf(L"Thread32First failed. Error: %ld", GetLastError());
		CloseHandle(hSnapshot);
		return EXIT_FAILURE;
	}

	do {
		if (TE.th32OwnerProcessID == PID) { 
			wprintf(L"%-8d | %-8d\n", TE.th32ThreadID, TE.tpBasePri); 
		}
	} while (Thread32Next(hSnapshot, &TE));

	CloseHandle(hSnapshot);

	return EXIT_SUCCESS;
}