# Windows Process and Thread Enumeration (NtQuerySystemInformation)

This project demonstrates how to enumerate processes and retrieve a thread handle using the Windows Native API.

## Features

- Find a process by name
- Retrieve Process ID (PID)
- Enumerate threads of a target process
- Open a thread handle

## Techniques Used

- NtQuerySystemInformation
- SYSTEM_PROCESS_INFORMATION parsing
- Windows Native API usage
- Dynamic buffer allocation

## Requirements

- Windows
- Visual Studio
- ntdll.lib

## Build

Compile using a C compiler and link against `ntdll.lib`.

cl /EHsc implant.cpp /link ntdll.lib

## Usage

1. Start a target process (e.g., notepad.exe).
2. Run the program.
3. The program will locate the process and open a thread handle.

## Notes

This project is intended for educational and research purposes to understand Windows internals and Native API behavior.
