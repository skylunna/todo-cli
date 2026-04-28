#pragma once
#include <string>
#include <vector>

struct Task {
    int id;
    std::string title;
    bool done;
};

class TodoManager {
public:
    void add(const std::string& title);
    void list() const;
    void complete(int id);
    void remove(int id);

private:
    std::vector<Task> tasks_;
    int next_id_ = 1;
};