#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <cctype>

// Funksione te perbashketa: marrja e inputit dhe ruajtja lokale.
struct EndInput {};
inline std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string text;
    if (!std::getline(std::cin, text)) throw EndInput{};
    return text;
}
inline std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        auto s = readText(prompt);
        if (s.find_first_not_of(" \t") != std::string::npos) return s;
        std::cout << "Vlera nuk mund te jete bosh.\n";
    }
}
template<typename T>
T readNumber(const std::string& prompt, T min, T max) {
    while (true) {
        std::istringstream in(readText(prompt));
        T value; char extra;
        if (in >> value && !(in >> extra) && std::isfinite(static_cast<double>(value))
            && value >= min && value <= max) return value;
        std::cout << "Vlere jo valide. Provoni perseri.\n";
    }
}
inline bool validDate(const std::string& d) {
    if (d.size()!=10 || d[4]!='-' || d[7]!='-') return false;
    for (size_t i=0;i<d.size();++i)
        if (i!=4 && i!=7 && !std::isdigit(static_cast<unsigned char>(d[i]))) return false;
    int y=std::stoi(d.substr(0,4)), m=std::stoi(d.substr(5,2)), day=std::stoi(d.substr(8,2));
    if (y<1900 || m<1 || m>12) return false;
    int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if ((y%4==0 && y%100!=0)||y%400==0) days[1]=29;
    return day>=1 && day<=days[m-1];
}
inline std::string readDate() {
    while (true) {
        auto s=readText("Data (YYYY-MM-DD): ");
        if (validDate(s)) return s;
        std::cout<<"Data nuk eshte valide.\n";
    }
}
inline bool validTime(const std::string& t) {
    if(t.size()!=5||t[2]!=':') return false;
    for(size_t i=0;i<t.size();++i)
        if(i!=2&&!std::isdigit(static_cast<unsigned char>(t[i]))) return false;
    return std::stoi(t.substr(0,2))<24&&std::stoi(t.substr(3,2))<60;
}
inline std::string readTime() {
    while(true) {
        auto t=readText("Ora (HH:MM): ");
        if(validTime(t)) return t;
        std::cout<<"Ora nuk eshte valide.\n";
    }
}
inline bool appendRecord(const std::string& file, const std::string& row) {
    std::ofstream out(file,std::ios::app);
    if(!out) return false;
    out<<row<<'\n';
    out.close();
    return !out.fail();
}
inline bool saveRecord(const std::string& file,const std::string& row) {
    bool ok=appendRecord(file,row);
    std::cout<<(ok?"Regjistrimi u ruajt.\n":"Gabim: regjistrimi nuk u ruajt.\n");
    return ok;
}
inline void showHistoryFile(const std::string& file,const std::string& title) {
    std::cout<<"\n--- "<<title<<" ---\n";
    std::ifstream in(file);
    if(!in) { std::cout<<"Nuk ka te dhena ose skedari nuk mund te lexohet.\n"; return; }
    std::string line; bool any=false;
    while(std::getline(in,line)) { if(!line.empty()) { std::cout<<line<<'\n'; any=true; } }
    if(!any) std::cout<<"Nuk ka regjistrime.\n";
    if(in.bad()) std::cout<<"Gabim gjate leximit.\n";
}
