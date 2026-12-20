"""Testim integrues me te dhena fiktive: python3 tests/test_demo.py ./myhealth"""
import pathlib
import subprocess
import tempfile
import sys

exe=pathlib.Path(sys.argv[1] if len(sys.argv)>1 else "./myhealth").resolve()
checks=0
def check(condition,message):
    global checks
    assert condition,message
    checks+=1
with tempfile.TemporaryDirectory() as folder:
    d=pathlib.Path(folder)
    def run(lines):
        r=subprocess.run([str(exe)],input="\n".join(lines)+"\n",text=True,capture_output=True,cwd=d,check=True,timeout=10)
        return r.stdout
    output=run(["bad","1","1","2027-02-30","2027-01-01","-1","5000","3.5","45","2","0",
                "2","1","2027-01-01","Mengjes","Ushqim Demo","2","2027-01-01","250","3","0",
                "3","2","1","2027-01-01","8","1","2027-01-02","6","1","2027-01-02","7","2","3","0",
                "4","1","2027-01-01","72","2","2027-01-01","70","100","2","2027-01-01","120","80",
                "3","2027-01-01","Bari Demo","25:00","08:00","4","0","5","0"])
    check("Vlere jo valide" in output,"Invalid menu or number")
    check("Data nuk eshte valide" in output,"Invalid date")
    check("hapa: 5000" in output,"Activity")
    check("km: 3.50" in output,"Distance")
    check("Ushqim Demo" in output,"Meal")
    check("uji (ml): 250" in output,"Water")
    check("Nuk ka regjistrime" in output,"Empty sleep average")
    check("2 neteve te fundit te regjistruara: 7.50 ore" in output,"Sleep average with corrected duplicate")
    check("pulsi: 72 bpm" in output,"Pulse")
    check("Kontrolloni renditjen" in output,"Reject reversed pressure")
    check("tensioni: 120/80" in output,"Pressure")
    check("Ora nuk eshte valide" in output,"Invalid time")
    check("ora: 08:00 | bari: Bari Demo" in output,"Schedule")
    check("nuk dergon njoftime automatike" in output,"Limit stated")
    check(len(list(d.glob("*.log")))==5,"Five storage files")
    check("70/100" not in (d/"health.log").read_text(),"Invalid value not stored")
    again=run(["5","0"])
    check("hapa: 5000" in again and "Bari Demo" in again and "Ushqim Demo" in again,"Reload after restart")
    check("Mirupafshim" in again,"Graceful exit")
    # EOF without a full record
    incomplete=run(["1","1","2027-01-03"])
    check("Inputi perfundoi" in incomplete,"EOF handled")
    check(len((d/"activity.log").read_text().splitlines())==1,"No partial save")
print(f"{checks} kontrolle kaluan me sukses.")
