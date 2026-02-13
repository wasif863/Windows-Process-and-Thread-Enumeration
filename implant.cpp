#include<stdio.h>
#include <windows.h>
#include <winternl.h>
#define STATUS_INFO_LENGTH_MISMATCH ((NTSTATUS)0xc0000004)

#pragma comment(lib , "ntdll.lib")

typedef NTSTATUS (NTAPI *NtQuerySystemInformation_t)(
    SYSTEM_INFORMATION_CLASS, 
    PVOID, 
    ULONG, 
    PULONG
);

int FindProcess(const wchar_t* procName){
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll"); 

    if(!hNtdll) return 0; 

    NtQuerySystemInformation_t NtQuerySystemInformation =(NtQuerySystemInformation_t) GetProcAddress(hNtdll , "NtQuerySystemInformation");

    if(!NtQuerySystemInformation) return 0; 


    ULONG buffersize = 0x1000; 
    ULONG returnLen = 0; 
    PVOID buffer = NULL; 

    //Loading all the Process information in Memory 

    while(TRUE){ 
        buffer = malloc(buffersize); 

        if(!buffer) return 0; 

        NTSTATUS status = NtQuerySystemInformation(SystemProcessInformation , buffer , buffersize , &returnLen); 

        if(status == STATUS_INFO_LENGTH_MISMATCH){

            free(buffer); 

            buffersize = buffersize * 2; 
        }
        else if(status < 0){

            free(buffer);

            return 0; 
        }
        else
            break; 
    }
    PSYSTEM_PROCESS_INFORMATION spi = (PSYSTEM_PROCESS_INFORMATION) buffer; 

    DWORD foundPID = 0; 

    //Searching for the Process ID

    while(TRUE){
        if(spi->ImageName.Buffer && _wcsicmp(spi->ImageName.Buffer , procName) == 0){

            foundPID = (DWORD)(ULONG_PTR)spi->UniqueProcessId;

            break;  
        }
        if(spi->NextEntryOffset == 0) break; 

        spi = (PSYSTEM_PROCESS_INFORMATION)((BYTE*)spi + spi->NextEntryOffset); 
    }
    free(buffer); 

    return foundPID; 
}
HANDLE FindThread(DWORD pid){

        HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");

        if(!hNtdll) return 0; 

        NtQuerySystemInformation_t NtQuerySystemInformation = (NtQuerySystemInformation_t)GetProcAddress(hNtdll , "NtQuerySystemInformation"); 

        if(!NtQuerySystemInformation) return 0; 

        ULONG buffersize = 0x1000; 
        ULONG returnLen = 0; 
        PVOID buffer = NULL; 

        while(TRUE){
            buffer = malloc(buffersize); 

            NTSTATUS status = NtQuerySystemInformation(SystemProcessInformation , buffer , buffersize , &returnLen); 

            if(status == STATUS_INFO_LENGTH_MISMATCH){

                free(buffer); 

                buffersize = buffersize * 2; 
            }
            else if(status < 0){
                free(buffer); 

                return NULL; 
            }
            else{
                break; 
            }
        }
        PSYSTEM_PROCESS_INFORMATION spi = (PSYSTEM_PROCESS_INFORMATION)buffer; 

        HANDLE hThread = NULL; 

        while(TRUE){
            if((DWORD)(ULONG_PTR)spi->UniqueProcessId == pid){

                SYSTEM_THREAD_INFORMATION *threads = (SYSTEM_THREAD_INFORMATION*)(spi + 1); 

                if(spi->NumberOfThreads > 0){

                    DWORD firstTID =(DWORD)(ULONG_PTR)threads[0].ClientId.UniqueThread; 

                    hThread = OpenThread(THREAD_ALL_ACCESS , FALSE , firstTID); 
                }
                break; 
            }
            if(spi->NextEntryOffset == 0) break;

             spi = (PSYSTEM_PROCESS_INFORMATION)((BYTE*)spi + spi->NextEntryOffset); 

        }

        free(buffer); 

        return hThread; 
}
int main()
{

    const wchar_t *procname = L"notepad.exe";

    DWORD pid = FindProcess(procname); 

    printf("Process ID : %d\n" , pid); 

    HANDLE hThread = FindThread(pid); 

    printf("Thread Handle : %p\n" , hThread); 

    CloseHandle(hThread); 

    return 0;
}

