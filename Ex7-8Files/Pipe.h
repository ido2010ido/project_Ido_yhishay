/****************************** Module Header ******************************\
* Module Name:	CppNamedPipeClient.cpp
* Project:		CppNamedPipeClient
* Copyright (c) Microsoft Corporation.
*
* Named pipe is a mechanism for one-way or bi-directional inter-process
* communication between the pipe server and one or more pipe clients in the
* local machine or across the computers in the intranet:
*
* PIPE_ACCESS_INBOUND:
* Client (GENERIC_WRITE) ---> Server (GENERIC_READ)
*
* PIPE_ACCESS_OUTBOUND:
* Client (GENERIC_READ) <--- Server (GENERIC_WRITE)
*
* PIPE_ACCESS_DUPLEX:
* Client (GENERIC_READ or GENERIC_WRITE, or both) <-->
* Server (GENERIC_READ and GENERIC_WRITE)
*
* This sample demonstrates a named pipe client that attempts to connect to
* the pipe server, \\.\pipe\HelloWorld, with the GENERIC_READ and
* GENERIC_WRITE permissions. The client writes a message to the pipe server
* and receive its response.
*
* This source is subject to the Microsoft Public License.
* See http://www.microsoft.com/opensource/licenses.mspx#Ms-PL.
* All other rights reserved.
*
* History:
* * 1/11/2009 11:20 PM Jialiang Ge Created
\***************************************************************************/

#pragma once
#pragma region Includes

#ifdef _WIN32
#include "stdafx.h"
#include <windows.h>
#include <tchar.h>
#include <conio.h>
#endif

#include <string>
#include <stdio.h>
#include <iostream>
#include <sstream>

#pragma endregion

#define BUFFER_SIZE		1024

class Pipe
{
private:
#ifdef _WIN32
	HANDLE hPipe;
	LPTSTR  strPipeName;
#endif

public:

	Pipe() // set the pipe name
	{
#ifdef _WIN32

		strPipeName = (LPTSTR)TEXT("\\\\.\\pipe\\chessPipe");
#endif
	}

	bool connect() // connect to the graphics
	{
#ifdef _WIN32
		hPipe = CreateFile(
			strPipeName,
			GENERIC_READ |
			GENERIC_WRITE,
			0,
			NULL,
			OPEN_EXISTING,
			0,
			NULL);

		if (hPipe != INVALID_HANDLE_VALUE)
        {
			return true;
        }

		if (
			GetLastError() != ERROR_PIPE_BUSY
			||

			!WaitNamedPipe(strPipeName, 5000))
		{
			return false;
		}
        hPipe = CreateFile(
            strPipeName,
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            OPEN_EXISTING,
            0,
            NULL);
        return hPipe != INVALID_HANDLE_VALUE;
#endif

		return true;

	}

	bool sendMessageToGraphics(char* msg) // send a message to the graphics
	{
#ifdef _WIN32

		char* chRequest = msg;
		DWORD cbBytesWritten, cbRequestBytes;

		cbRequestBytes = sizeof(TCHAR) * (lstrlen((chRequest)) + 1);

		BOOL bResult = WriteFile(
			hPipe,
			chRequest,
			cbRequestBytes,
			&cbBytesWritten,
			NULL);

        if (!bResult || cbRequestBytes != cbBytesWritten)
		{
			return false;
		}
#endif
		return true;

	}

	bool sendMessageToGraphics(const char* msg) // send a message to the graphics
	{
#ifdef _WIN32

        const char* chRequest = msg;
		DWORD cbBytesWritten, cbRequestBytes;

		cbRequestBytes = sizeof(TCHAR) * (lstrlen((chRequest)) + 1);

		BOOL bResult = WriteFile(
			hPipe,
			chRequest,
			cbRequestBytes,
			&cbBytesWritten,
			NULL);

        if (!bResult || cbRequestBytes != cbBytesWritten)
		{
			return false;
		}
#endif
		return true;

	}

    std::string getMessageFromGraphics() // read a message from the graphics
	{
#ifdef _WIN32

		DWORD cbBytesRead;
		DWORD cbReplyBytes;
		TCHAR chReply[BUFFER_SIZE];

		cbReplyBytes = sizeof(TCHAR) * BUFFER_SIZE;
		BOOL bResult = ReadFile(
			hPipe,
			chReply,
			cbReplyBytes,
			&cbBytesRead,
			NULL);

		if (!bResult && GetLastError() != ERROR_MORE_DATA)
		{
			return "";
		}
		std::string s = chReply;

		std::streambuf* orig = std::cin.rdbuf();
		std::istringstream input(s);
		std::cin.rdbuf(input.rdbuf());
		std::cin >> s;
		std::cin.rdbuf(orig);

		return s;
#endif
		std::string str_input;
		std::cin >> str_input;
		return str_input;
	}

	void close() // close the pipe
	{
#ifdef _WIN32

		CloseHandle(hPipe);
#endif
	}

};
