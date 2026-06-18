#include "Installer.hpp"

#include <iostream>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <string>
#include <vector>
#include <windows.h>

namespace {
std::string BuildCommandLine(const Package &package) {
    std::string commandLine = "\"" + package.path + "\"";

    if (!package.args.empty()) {
        commandLine += ' ';
        commandLine += package.args;
    }

    return commandLine;
}
} // namespace
#endif

bool InstallPackage(const Package &package) {
    std::cout << "Installing: " << package.name << '\n';
    std::cout << "Path: " << package.path << '\n';
    std::cout << "Args: " << package.args << '\n';

#ifdef _WIN32
    auto commandLine = BuildCommandLine(package);
    std::vector<char> commandLineBuffer(commandLine.begin(), commandLine.end());
    commandLineBuffer.push_back('\0');

    STARTUPINFOA startupInfo{};
    startupInfo.cb = sizeof(startupInfo);

    PROCESS_INFORMATION processInfo{};

    const BOOL started = CreateProcessA(
        nullptr,
        commandLineBuffer.data(),
        nullptr,
        nullptr,
        FALSE,
        0,
        nullptr,
        nullptr,
        &startupInfo,
        &processInfo
    );

    if (!started) {
        std::cerr << "Failed to start process. Error code: " << GetLastError() << '\n';
        return false;
    }

    WaitForSingleObject(processInfo.hProcess, INFINITE);

    DWORD exitCode = 1;
    const BOOL hasExitCode = GetExitCodeProcess(processInfo.hProcess, &exitCode);

    CloseHandle(processInfo.hThread);
    CloseHandle(processInfo.hProcess);

    if (!hasExitCode) {
        std::cerr << "Failed to read process exit code. Error code: " << GetLastError() << '\n';
        return false;
    }

    if (exitCode != 0) {
        std::cerr << "Process exited with code: " << exitCode << '\n';
    }

    return exitCode == 0;
#else
    return true;
#endif
}
