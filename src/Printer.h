#pragma once
#include <string>
#include <vector>
#include <future>
using namespace std;

class Printer{
private:
    vector<future<string>> tasks;

    static string writeFile(const string& folder,const string& filename,const string& content);

public:
    void print(const string& folder,const string& filename,const string& content);
    vector<string> collectResults();
    void waitAll();
};