#include "Logger.h"
#include <fstream>
#include <windows.h>
namespace Logger {
void Info(const char* message) {
    char path[MAX_PATH] = {};
    GetModuleFileNameA(nullptr,path,MAX_PATH);
    std::string p(path);
    auto slash=p.find_last_of("\\\\/");
    if(slash!=std::string::npos) p.resize(slash+1);
    p += "LegacyTrainer.log";
    std::ofstream f(p,std::ios::app);
    if(f) f << "[LegacyTrainer] " << message << "\\n";
}
}
