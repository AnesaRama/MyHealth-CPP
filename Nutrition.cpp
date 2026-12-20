#include "Common.h"
#include "Modules.h"
// Azra Kera - regjistrimi i vakteve dhe ujit.
const std::string NUTRITION_FILE="nutrition.log";
void nutritionHistory() { showHistoryFile(NUTRITION_FILE,"Ushqyerja dhe uji"); }
void nutritionMenu() {
    while(true) {
        std::cout<<"\n1. Regjistro vaktin\n2. Regjistro ujin\n3. Historiku\n0. Kthehu\n";
        int choice=readNumber<int>("Opsioni: ",0,3);
        if(choice==0) return;
        if(choice==3) { nutritionHistory(); continue; }
        auto date=readDate();
        std::ostringstream row;
        row<<date;
        if(choice==1) {
            auto meal=readNonEmpty("Lloji i vaktit: ");
            auto foods=readNonEmpty("Pershkrimi i ushqimit: ");
            row<<" | vakt: "<<meal<<" | ushqim: "<<foods;
        } else {
            int ml=readNumber<int>("Uji i regjistruar (ml): ",1,100000);
            row<<" | uji (ml): "<<ml;
        }
        saveRecord(NUTRITION_FILE,row.str());
    }
}
