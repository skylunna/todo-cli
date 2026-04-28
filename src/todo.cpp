#include "todo.h"
#include <iostream>
#include <algorithm>

void TodoManager::add(const std::string& title) {
    tasks_.push_back({next_id_++, title, false});
    std::cout << "任务已添加: " << title << " (ID: " << tasks_.back().id << ")\n";
}

void TodoManager::list() const {
    if (tasks_.empty()) {
        std::cout << " 暂无任务。\n";
        return;
    }
    std::cout << "任务列表:\n";
    for (const auto& t : tasks_) {
        std::cout << "  [" << (t.done ? "x" : " ") << "] "
            << t.id << ". " << t.title << "\n";
    }
}

void TodoManager::complete(int id) {
    for (auto& t : tasks_) {
        if (t.id == id) {
            t.done = true;
            std::cout << " 任务已完成: " << t.title << "\n";
            return;
        }
    }
    std::cout << " 未找到 ID 为 " << id << " 的任务。\n";
}

void TodoManager::remove(int id) {
    auto it = std::find_if(tasks_.begin(), tasks_.end(),
                           [id](const Task& t){ return t.id == id; });
    if (it != tasks_.end()) {
        std::cout << " 已删除任务: " << it->title << "\n";
        tasks_.erase(it);
    } else {
        std::cout << " 未找到 ID 为 " << id << " 的任务。\n";
    }
}