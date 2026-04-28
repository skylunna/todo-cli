#include "todo.h"
#include <iostream>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>


std::string to_utf8(const std::string& str) {
    if (str.empty()) return "";
    int wlen = MultiByteToWideChar(GetConsoleCP(), 0, str.c_str(), -1, nullptr, 0);
    std::wstring wstr(wlen, 0);
    MultiByteToWideChar(GetConsoleCP(), 0, str.c_str(), -1, wstr.data(), wlen);
    
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string u8str(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, u8str.data(), len, nullptr, nullptr);
    if (!u8str.empty()) u8str.pop_back();
    return u8str;
}
#endif

int main(int argc, char* argv[]) {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    if (argc < 2) {
        std::cout << "用法: ./todo_cli <命令> [参数]\n"
                  << "命令: add <任务名>, list, done <ID>, del <ID>\n";
        return 1;
    }

    TodoManager tm;
    
    std::string cmd = (argc > 1) ? argv[1] : "";
    #ifdef _WIN32
    cmd = to_utf8(cmd);
    #endif

    try {
        if (cmd == "add") {
            if (argc < 3) throw std::invalid_argument("请提供任务名称");
            std::string title = argv[2];
            #ifdef _WIN32
            title = to_utf8(title);
            #endif
            tm.add(title);
        } else if (cmd == "list") {
            tm.list();
        } else if (cmd == "done") {
            if (argc < 3) throw std::invalid_argument("请提供任务 ID");
            tm.complete(std::stoi(argv[2]));
        } else if (cmd == "del") {
            if (argc < 3) throw std::invalid_argument("请提供任务 ID");
            tm.remove(std::stoi(argv[2]));
        } else {
            throw std::runtime_error("未知命令: " + cmd);
        }
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << "\n";
        return 1;
    }

    return 0;
}