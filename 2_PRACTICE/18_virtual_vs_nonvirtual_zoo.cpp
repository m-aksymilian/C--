// ======================================================================
// READY PROGRAM 18: multilevel inheritance + virtual vs non-virtual - zoo
// Zwierze -> Ssak -> Pies / Kot, Zwierze -> Ptak; virtual glos(), non-virtual opis(),
// menu: the user picks an animal, the program shows what a base-class pointer calls
// Blocks used: CLS-10, CLS-12, CLS-05
// ======================================================================
//
// Treść zadania (wariant): Klasa bazowa Zwierze (imię, metoda wirtualna glos() i zwykła
// metoda opis()). Ssak dziedziczy po Zwierze i dodaje liczbę nóg, Pies i Kot dziedziczą po
// Ssak, Ptak dziedziczy po Zwierze. Użytkownik wybiera numer zwierzęcia (1..4, pytanie
// powtarzane aż do poprawnej wartości), a program wywołuje obie metody przez wskaźnik do klasy
// bazowej i pokazuje różnicę między metodą wirtualną a zwykłą.

#include <iostream>
#include <string>
using namespace std;

/********************************************************
 * nazwa klasy: Zwierze
 * opis klasy: klasa bazowa - dowolne zwierzę
 * pola: imie - imię zwierzęcia
 * autor: <numer zdającego>
 ********************************************************/
class Zwierze
{
protected:
    string imie;

public:
    Zwierze(string noweImie)
    {
        imie = noweImie;
    }

    virtual string glos()            // virtual: the OBJECT decides which version runs
    {
        return "(cisza)";
    }

    string opis()                    // NOT virtual: the POINTER type decides
    {
        return "zwierze " + imie;
    }
};

/********************************************************
 * nazwa klasy: Ssak
 * opis klasy: ssak - zwierzę z liczbą nóg
 * pola: nogi - liczba nóg
 * autor: <numer zdającego>
 ********************************************************/
class Ssak : public Zwierze
{
protected:
    int nogi;

public:
    Ssak(string noweImie, int liczbaNog) : Zwierze(noweImie)
    {
        nogi = liczbaNog;
    }

    string opis()
    {
        return "ssak " + imie + ", nogi: " + to_string(nogi);
    }
};

/********************************************************
 * nazwa klasy: Pies
 * opis klasy: pies - ssak, szczeka
 * pola: brak
 * autor: <numer zdającego>
 ********************************************************/
class Pies : public Ssak
{
public:
    Pies(string noweImie) : Ssak(noweImie, 4)
    {
    }

    string glos()
    {
        return "Hau!";
    }
};

/********************************************************
 * nazwa klasy: Kot
 * opis klasy: kot - ssak, miauczy
 * pola: brak
 * autor: <numer zdającego>
 ********************************************************/
class Kot : public Ssak
{
public:
    Kot(string noweImie) : Ssak(noweImie, 4)
    {
    }

    string glos()
    {
        return "Miau!";
    }
};

/********************************************************
 * nazwa klasy: Ptak
 * opis klasy: ptak - zwierzę, ćwierka
 * pola: brak
 * autor: <numer zdającego>
 ********************************************************/
class Ptak : public Zwierze
{
public:
    Ptak(string noweImie) : Zwierze(noweImie)
    {
    }

    string glos()
    {
        return "Cwir!";
    }
};

/********************************************************
 * nazwa funkcji: wczytajNumer
 * opis funkcji: wczytuje numer zwierzęcia z zakresu 1..ile, pytanie jest powtarzane
 * parametry: ile - liczba zwierząt
 * zwracany typ i opis: int - poprawny numer zwierzęcia
 * autor: <numer zdającego>
 ********************************************************/
int wczytajNumer(int ile)
{
    int numer;
    do
    {
        cout << "Wybierz zwierze (1-" << ile << "): ";
        cin >> numer;
    } while (numer < 1 || numer > ile);
    return numer;
}

int main()
{
    Pies burek("Burek");
    Kot mruczek("Mruczek");
    Ssak kangur("Skippy", 2);
    Ptak tweety("Tweety");

    const int ILE = 4;
    Zwierze *zoo[ILE] = {&burek, &mruczek, &kangur, &tweety};

    cout << "Wszystkie zwierzeta (przez wskaznik Zwierze*):" << endl;
    for (int i = 0; i < ILE; i++)
    {
        cout << i + 1 << ". " << zoo[i]->opis() << " -> " << zoo[i]->glos() << endl;
    }

    int numer = wczytajNumer(ILE);
    Zwierze *wybrane = zoo[numer - 1];
    cout << "glos() przez Zwierze* (wirtualna): " << wybrane->glos() << endl;
    cout << "opis() przez Zwierze* (zwykla):    " << wybrane->opis() << endl;
    cout << "opis() wywolane na obiekcie Ssak:  " << kangur.opis() << endl;
    return 0;
}
