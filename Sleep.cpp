#include "Common.h"
#include "Modules.h"
#include <map>
// Blondina Loku - gjumi dhe mesatarja e regjistrimeve.
const std::string SLEEP_FILE="sleep.log";
void sleepHistory() { showHistoryFile(SLEEP_FILE,"Gjumi (data dhe oret)"); }
void showSleepAverage() {
    std::ifstream in(SLEEP_FILE);
    if(!in) { std::cout<<"Nuk ka regjistrime ose skedari nuk lexohet.\n"; return; }
    // Nese ka disa regjistrime per nje date, perdorim te fundit.
    std::map<std::string,double> nights;
    std::string line;
    while(std::getline(in,line)) {
        std::istringstream row(line); std::string date; double hours; char extra;
        if(row>>date>>hours && !(row>>extra) && validDate(date) &&
           std::isfinite(hours)&&hours>=0&&hours<=24) nights[date]=hours;
    }
    if(in.bad()) { std::cout<<"Gabim leximi.\n"; return; }
    double sum=0; int count=0;
    for(auto it=nights.rbegin();it!=nights.rend()&&count<7;++it) { sum+=it->second; ++count; }
    if(!count) { std::cout<<"Nuk ka regjistrime valide.\n"; return; }
    std::cout<<"Mesatarja e "<<count<<" neteve te fundit te regjistruara: "
             <<std::fixed<<std::setprecision(2)<<sum/count<<" ore.\n";
}
void sleepMenu() {
    while(true) {
        std::cout<<"\n1. Regjistro gjumin\n2. Mesatarja (deri ne 7 net te regjistruara)\n3. Historiku\n0. Kthehu\n";
        int choice=readNumber<int>("Opsioni: ",0,3);
        if(choice==0) return;
        if(choice==2) { showSleepAverage(); continue; }
        if(choice==3) { sleepHistory(); continue; }
        auto date=readDate();
        double hours=readNumber<double>("Oret e gjumit: ",0,24);
        std::ostringstream row;
        row<<date<<' '<<std::fixed<<std::setprecision(2)<<hours;
        saveRecord(SLEEP_FILE,row.str());
    }
}
