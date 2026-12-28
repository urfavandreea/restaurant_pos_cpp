#include "Printer.h"
#include <filesystem>
#include <fstream>
#include <chrono>
using namespace std;

namespace fs=std::filesystem;

string Printer::writeFile(const string& folder,const string& filename,const string& content){
    try{
        fs::create_directories(folder);
        fs::path path=fs::path(folder)/filename;
        int index=1;
        while(fs::exists(path)){
            fs::path p(filename);
            path=fs::path(folder)/(p.stem().string()+"_"+to_string(index)+p.extension().string());
            index++;
        }

        ofstream out(path);
        if(!out.is_open()){
            return "EROARE imprimare: nu s-a putut deschide "+path.string();
        }
        out<<content;
        out.close();
        return "OK imprimare: "+path.string();
    }catch(const exception& e){
        return "EROARE imprimare: "+string(e.what());
    }
}

void Printer::print(const string& folder,const string& filename,const string& content){
    tasks.push_back(async(launch::async,&Printer::writeFile,folder,filename,content));
}

vector<string> Printer::collectResults(){
    vector<string> results;
    for(auto it=tasks.begin();it!=tasks.end();){
        if(it->wait_for(chrono::seconds(0))==future_status::ready){
            results.push_back(it->get());
            it=tasks.erase(it);
        }else{
            ++it;
        }
    }
    return results;
}

void Printer::waitAll(){
    for(size_t i=0;i<tasks.size();i++){
        tasks[i].wait();
    }
}