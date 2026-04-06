#include <iostream>
#include <string>
#include <conio.h>
using namespace std;

//Task
enum Ixtisas {
    UMUMITERAPEVT,
    KARDIOLOG,
    NEVROLOG,
    CERRAH
};

string ixtisasToString(Ixtisas i)
{
    if (i == UMUMITERAPEVT)
        return "Umumi Terapevt";
    if (i == KARDIOLOG)
        return "Kardiolog";
    if (i == NEVROLOG)
        return "Nevrolog";
    if (i == CERRAH)
        return "Cerrah";
    return "Bilinmir";
}

struct Doctor {
    int id;
    string ad;
    string soyad;
    Ixtisas ixtisasi;
    int tecrube;
    string nomre;
    string mail;
};

Doctor doctors[100];
int doctorSay = 0;
int nextId = 1;

//ekran temizlemek
void ekranTemizle() {
    system("cls");
}

int menuSec(string secimler[], int n, string basliq)
{
    int secim = 0;
    while (true)
    {
        ekranTemizle();
        cout << basliq << endl;

        for (int i = 0; i < n; i++)
        {
            if (i == secim)
                cout << "-> " << secimler[i] << endl;
            else
                cout << " " << secimler[i] << endl;
        }

        cout << "\nYuxari/Ashagi + Enter ile secin" << endl;

        int tus = _getch();
        if (tus == 224)
        {
            tus = _getch();
            if (tus == 72 && secim > 0) secim--;
            if (tus == 80 && secim < n - 1) secim++;
        }
        if (tus == 13) return secim;
    }
}

// Doktor elave etme
void doktorElaveEt()
{
    if (doctorSay >= 100)
    {
        cout << "Artiq daha cox doktor elave etmek olmaz (max 100)!\n";
        _getch();
        return;
    }

    ekranTemizle();
    cout << "=== Yeni Doktor Elave Et ===\n\n";

    Doctor d;
    d.id = nextId++;

    cout << "Ad: "; getline(cin, d.ad);
    cout << "Soyad: "; getline(cin, d.soyad);

    string ixSec[4] = { "Umumi Terapevt", "Kardiolog", "Nevrolog", "Cerrah" };
    int ix = menuSec(ixSec, 4, "Ixtisas Secin:");
    d.ixtisasi = (Ixtisas)ix;

    cout << "Tecrube (il daxil edin): ";
    cin >> d.tecrube;
    cin.ignore();

    cout << "Nomre: "; getline(cin, d.nomre);
    cout << "Mail: "; getline(cin, d.mail);

    doctors[doctorSay] = d;
    doctorSay++;

    cout << "\nDoktor elave edildi. ID: " << d.id << endl;
    _getch();
}

//doktor yenile
void doktorYenile()
{
    ekranTemizle();
    if (doctorSay == 0)
    {
        cout << "doktor yoxdur!\n";
        _getch();
        return;
    }

    int id;
    cout << "Yenilenecek ID: ";
    cin >> id;
    cin.ignore();

    bool tapildi = false;
    for (int i = 0; i < doctorSay; i++)
    {
        if (doctors[i].id == id)
        {
            cout << "\nAd (" << doctors[i].ad << ") yeni deyer : ";
            string s; getline(cin, s);
            if (!s.empty()) doctors[i].ad = s;

            cout << "Soyad (" << doctors[i].soyad << ") yeni: ";
            getline(cin, s);
            if (!s.empty()) doctors[i].soyad = s;

            cout << "Tecrube (" << doctors[i].tecrube << ") yeni: ";
            getline(cin, s);
            if (!s.empty()) doctors[i].tecrube = stoi(s);

            cout << "\nYenileme edildi.\n";
            tapildi = true;
            _getch();
            return;
        }
    }

    if (!tapildi) {
        cout << "ID tapilmadi!\n";
    }
    _getch();
}

// Doktorlari goster
void doktorlariGoster() 
{
    string filtreler[3] =
    {
        "Hamisini Goster",
        "Ixtisasa gore Filtre",
        "Geri"
    };

    while (true)
    {
        int sec = menuSec(filtreler, 3, "=== Doktorlari Goster ===");
        if (sec == 2)
            break;

        ekranTemizle();
        cout << "ID Ad Soyad Ixtisas Tecrube Nomre Mail\n";
        cout << "--------------------------------------------------------------------\n";

        bool var = false;

        if (sec == 0)
        {
            for (int i = 0; i < doctorSay; i++)
            {
                cout << doctors[i].id << " " << doctors[i].ad << " " << doctors[i].soyad << " "
                    << ixtisasToString(doctors[i].ixtisasi) << " " << doctors[i].tecrube
                    << " " << doctors[i].nomre << " " << doctors[i].mail << endl;
                var = true;
            }
        }
        else if (sec == 1)
        {
            string ixSec[4] = { "Umumi Terapevt", "Kardiolog", "Nevrolog", "Cerrah" };
            int ix = menuSec(ixSec, 4, "Ixtisas Secin:");
            Ixtisas secilen = (Ixtisas)ix;

            for (int i = 0; i < doctorSay; i++)
            {
                if (doctors[i].ixtisasi == secilen)
                {
                    cout << doctors[i].id << " " << doctors[i].ad << " " << doctors[i].soyad << " "
                        << ixtisasToString(doctors[i].ixtisasi) << " " << doctors[i].tecrube
                        << " " << doctors[i].nomre << " " << doctors[i].mail << endl;
                    var = true;
                }
            }
        }

        if (!var) cout << "Heç bir doktor tapilmadi.\n";

        cout << "\nDavam etmek ucun bir tusa basin...";
        _getch();
    }
}

// ID ile getirmek
void idIleGetir()
{
    ekranTemizle();
    if (doctorSay == 0)
    {
        cout << "heç bir doktor yoxdur!\n";
        _getch();
        return;
    }

    int id;
    cout << "Axtarilacaq ID: ";
    cin >> id;
    cin.ignore();

    bool tapildi = false;
    for (int i = 0; i < doctorSay; i++)
    {
        if (doctors[i].id == id)
        {
            cout << "\nID: " << doctors[i].id
                << "\nAd: " << doctors[i].ad
                << "\nSoyad: " << doctors[i].soyad
                << "\nIxtisas: " << ixtisasToString(doctors[i].ixtisasi)
                << "\nTecrube: " << doctors[i].tecrube
                << "\nNomre: " << doctors[i].nomre
                << "\nMail: " << doctors[i].mail << endl;
            tapildi = true;
            break;
        }
    }
    if (!tapildi) cout << "bu ID ile doktor yoxdur !\n";

    _getch();
}

int main()
{
    string anaMenu[5] =
    {
        "Doktor Elave Et",
        "Doktor Yenile",
        "Doktorlari Goster",
        "ID ile Getir",
        "Cixis"
    };

    while (true)
    {
        int secim = menuSec(anaMenu, 5, "===🥼👩‍⚕️Doktor Idare Sistemi   💉💊 ===");

        if (secim == 0) doktorElaveEt();
        else if (secim == 1) doktorYenile();
        else if (secim == 2) doktorlariGoster();
        else if (secim == 3) idIleGetir();
        else if (secim == 4)
        {
            cout << "Proqramdan cixilir...\n";
            break;
        }
    }
    return 0;
}