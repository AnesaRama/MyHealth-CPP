# My Health – Aplikacionet Shëndetësore
**Universiteti i Prishtinës “Hasan Prishtina”**  
**Tema:** Teknologji për një jetë më të shëndetshme  
**Gjuha programuese:** C++17

## Anëtarët dhe modulet

| Anëtari | Përgjegjësia | Skedari | Branch |
|---|---|---|---|
| Anesa Rama | Aktiviteti fizik: hapat, distanca, minutat | Activity.cpp | feature/activity |
| Azra Kera | Ushqyerja: vaktet, uji | Nutrition.cpp | feature/nutrition |
| Blondina Loku | Gjumi: historiku dhe mesatarja deri në 7 net të regjistruara | Sleep.cpp | feature/sleep |
| Elon Kastrati | Pulsi, tensioni, oraret e barnave | Health.cpp | feature/health |

## Qëllimi dhe funksionimi
Aplikacioni studentor demonstron katër llojet e aplikacioneve shëndetësore nga prezantimi i grupit. Përdoruesi zgjedh një modul në konsolë, vendos të dhëna fiktive manualisht, programi kontrollon formatin dhe i ruan në skedarë lokalë. Historiku i secilit modul ose historiku i plotë mund të shfaqet edhe pas rinisjes.

Prototipi nuk lidhet me sensorë, nuk jep diagnoza, plane ushqyerjeje ose interpretime mjekësore dhe nuk dërgon njoftime automatike për barna. Orari është vetëm një listë demonstruese. Mos përdorni të dhëna reale shëndetësore. Skedarët lokalë nuk janë të enkriptuar dhe janë përjashtuar nga Git.

## Nisja

Në terminalin e dosjes së projektit, me GCC/MinGW-w64 dhe C++17:

    g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Activity.cpp Nutrition.cpp Sleep.cpp Health.cpp -o myhealth

Linux/macOS: `./myhealth`  
Windows PowerShell: `.\myhealth.exe`

## Menuja
1. Aktiviteti fizik
2. Ushqyerja dhe uji
3. Monitorimi i gjumit
4. Monitorimi i shëndetit
5. Historiku i plotë
0. Dalja

Çdo modul ka nënmenunë e vet. Opsioni 0 në nënmenu kthen përdoruesin te menuja kryesore. Regjistrimet ruhen menjëherë në skedarët activity.log, nutrition.log, sleep.log, health.log dhe reminders.log. Mesatarja e gjumit përdor deri në shtatë datat më të fundit të regjistruara; nëse një datë përsëritet, merret regjistrimi i fundit. Nuk presupozon se datat janë të njëpasnjëshme.

## Struktura dhe bashkëpunimi
main.cpp lidh menunë kryesore; Common.h përmban validimin dhe ruajtjen e të dhënave; Modules.h deklaron funksionet e moduleve. Katër modulet janë bashkuar në main përmes Pull Requests në GitHub.

## Testimi
Pas kompilimit, nëse keni Python 3 (vetëm për testim; aplikacioni është tërësisht C++):

    python3 tests/test_demo.py ./myhealth

Në Windows mund të përdorni `python tests/test_demo.py myhealth.exe`.

Testi përdor skedarë të përkohshëm dhe të dhëna fiktive; kontrollon të katër modulet, hyrjet e pasakta, ruajtjen, historikun dhe rihapjen.

## Projekti 5
Diagrami i rrjedhës së programit për Grupin 5(3) gjendet në skedarin Grupi5(3).drawio dhe mund të hapet në https://app.diagrams.net/.


## Si të kontribuoni

1. Klononi projektin me git clone.
2. Përditësoni kopjen lokale me git pull.
3. Krijoni një branch për ndryshimet.
4. Ruani ndryshimet me git add dhe git commit.
5. Dërgoni ndryshimet me git push.
6. Hapni një Pull Request për shqyrtim dhe bashkim në main.