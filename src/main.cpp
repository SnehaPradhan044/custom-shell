// src/main.cpp
// Minimal custom shell - very small and easy
#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

vector<string> split(const string &s) {
    vector<string> t;
    string cur;
    istringstream iss(s);
    while (iss >> cur) t.push_back(cur);
    return t;
}

int main() {
    string line;
    while (true) {
        // prompt
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd))) cout << "myshell:" << cwd << "$ ";
        else cout << "myshell$ ";
        cout.flush();

        if (!getline(cin, line)) break; // ctrl+d to exit
        if (line.empty()) continue;

        auto tokens = split(line);
        if (tokens.empty()) continue;

        // builtin: exit
        if (tokens[0] == "exit") return 0;

        // builtin: cd
        if (tokens[0] == "cd") {
            string dir = (tokens.size() > 1) ? tokens[1] : getenv("HOME");
            if (chdir(dir.c_str()) != 0) perror("cd");
            continue;
        }

        // run external command
        pid_t pid = fork();
        if (pid == 0) {
            // child
            vector<char*> argv;
            for (auto &s : tokens) argv.push_back(const_cast<char*>(s.c_str()));
            argv.push_back(nullptr);
            execvp(argv[0], argv.data());
            perror("exec"); // if exec fails
            return 1;
        } else if (pid > 0) {
            // parent: wait
            int status = 0;
            waitpid(pid, &status, 0);
        } else {
            perror("fork");
        }
    }
    return 0;
}
