#include "Common.h"
#include "Modules.h"
// Anesa Rama - aktiviteti fizik.
const std::string ACTIVITY_FILE="activity.log";
void activityHistory() { showHistoryFile(ACTIVITY_FILE,"Aktiviteti fizik"); }
void activityMenu() {
    while(true) {
        std::cout<<"\n1. Regjistro aktivitetin\n2. Historiku\n0. Kthehu\n";
        int choice=readNumber<int>("Opsioni: ",0,2);
        if(choice==0) return;
        if(choice==2) { activityHistory(); continue; }
        auto date=readDate();
        int steps=readNumber<int>("Numri i hapave: ",0,1000000);
        double km=readNumber<double>("Distanca e regjistruar (km): ",0,10000);
        int minutes=readNumber<int>("Minutat e aktivitetit: ",0,1440);
        std::ostringstream row;
        row<<date<<" | hapa: "<<steps<<" | km: "<<std::fixed<<std::setprecision(2)<<km
           <<" | minuta: "<<minutes;
        saveRecord(ACTIVITY_FILE,row.str());
    }
}
