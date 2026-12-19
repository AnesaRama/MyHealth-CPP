#include "Common.h"
#include "Modules.h"
// Elon Kastrati - matjet fiktive dhe lista e orareve te barnave.
const std::string HEALTH_FILE="health.log";
const std::string REMINDER_FILE="reminders.log";
void healthHistory() {
    showHistoryFile(HEALTH_FILE,"Matjet shendetesore fiktive");
    showHistoryFile(REMINDER_FILE,"Orari i barnave (vetem liste)");
}
void healthMenu() {
    while(true) {
        std::cout<<"\n1. Regjistro pulsin\n2. Regjistro tensionin\n3. Shto orar per barna\n4. Historiku dhe oraret\n0. Kthehu\n";
        int choice=readNumber<int>("Opsioni: ",0,4);
        if(choice==0) return;
        if(choice==4) { healthHistory(); continue; }
        auto date=readDate();
        std::ostringstream row; row<<date;
        if(choice==1) {
            int pulse=readNumber<int>("Pulsi fiktiv (rrahje/min): ",1,1000);
            row<<" | pulsi: "<<pulse<<" bpm";
            saveRecord(HEALTH_FILE,row.str());
        } else if(choice==2) {
            int sys=readNumber<int>("Tensioni sistolik fiktiv (mmHg): ",1,1000);
            int dia=readNumber<int>("Tensioni diastolik fiktiv (mmHg): ",1,1000);
            if(sys<dia) { std::cout<<"Kontrolloni renditjen e vlerave. Nuk u ruajt.\n"; continue; }
            row<<" | tensioni: "<<sys<<"/"<<dia<<" mmHg";
            saveRecord(HEALTH_FILE,row.str());
        } else {
            auto name=readNonEmpty("Emri i barit fiktiv: ");
            auto time=readTime();
            row<<" | ora: "<<time<<" | bari: "<<name;
            if(saveRecord(REMINDER_FILE,row.str()))
                std::cout<<"U shtua ne liste; aplikacioni nuk dergon njoftime automatike.\n";
        }
    }
}
