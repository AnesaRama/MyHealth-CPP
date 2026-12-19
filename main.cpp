#include "Common.h"
#include "Modules.h"

void showMenu() {
    std::cout<<"\n=====================================\n"
             <<"               MY HEALTH\n"
             <<"        Aplikacionet Shendetesore\n"
             <<"=====================================\n"
             <<"1. Aktiviteti fizik\n2. Ushqyerja dhe uji\n"
             <<"3. Monitorimi i gjumit\n4. Monitorimi i shendetit\n"
             <<"5. Historiku i plote\n0. Dil nga aplikacioni\n";
}
int main() {
    std::cout<<"Prototip studentor; perdorni vetem te dhena fiktive.\n";
    try {
        while(true) {
            showMenu();
            switch(readNumber<int>("Zgjedhni opsionin: ",0,5)) {
                case 1: activityMenu(); break;
                case 2: nutritionMenu(); break;
                case 3: sleepMenu(); break;
                case 4: healthMenu(); break;
                case 5: activityHistory(); nutritionHistory(); sleepHistory(); healthHistory(); break;
                case 0: std::cout<<"Mirupafshim!\n"; return 0;
            }
        }
    } catch(const EndInput&) { std::cout<<"\nInputi perfundoi. Mirupafshim!\n"; return 0; }
}
