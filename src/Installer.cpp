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
std::wstring Utf8ToWide(const std::string &text) {
    if (text.empty()) {
        return {};
    }

    const int size = MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        text.data(),
        static_cast<int>(text.size()),
        nullptr,
        0
    );

    if (size == 0) {
        return {};
    }

    std::wstring result(size, L'\0');
    MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        text.data(),
        static_cast<int>(text.size()),
        result.data(),
        size
    );

    return result;
}

std::wstring BuildCommandLine(const Package &package) {
    const auto path = Utf8ToWide(package.path);

    if (!package.path.empty() && path.empty()) {
        return {};
    }

    std::wstring commandLine = L"\"" + path + L"\"";

    if (!package.args.empty()) {
        const auto args = Utf8ToWide(package.args);

        if (args.empty()) {
            return {};
        }

        commandLine += L' ';
        commandLine += args;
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

    if (commandLine.empty()) {
        std::cerr << "Failed to build command line. Check that config.json is saved as UTF-8.\n";
        return false;
    }

    std::vector<wchar_t> commandLineBuffer(commandLine.begin(), commandLine.end());
    commandLineBuffer.push_back(L'\0');

    STARTUPINFOW startupInfo{};
    startupInfo.cb = sizeof(startupInfo);

    PROCESS_INFORMATION processInfo{};

    const BOOL started = CreateProcessW(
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
