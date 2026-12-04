// ======================================================================
// READY PROGRAM 17: abstract class + 3-level inheritance - payroll
// abstract Pracownik (pure virtual wynagrodzenie), derived Etatowy and Godzinowy,
// Kierownik derived from Etatowy (extends the parent's method), array of base-class pointers
// Blocks used: CLS-11, CLS-09, CLS-10
// ======================================================================
//
// Treść zadania (wariant): Abstrakcyjna klasa Pracownik przechowuje imię i ma czysto
// wirtualną metodę wynagrodzenie(). PracownikEtatowy dostaje stałą pensję, PracownikGodzinowy
// stawkę razy liczbę godzin, a Kierownik (pochodna PracownikEtatowy) pensję etatową plus
// dodatek. Program wyświetla wypłatę każdego pracownika, sumę wypłat i osobę z najwyższą wypłatą.

#include <iostream>
#include <string>
using namespace std;

/********************************************************
 * nazwa klasy: Pracownik
 * opis klasy: abstrakcyjna klasa bazowa pracownika
 * pola: imie - imię pracownika
 * autor: <numer zdającego>
 ********************************************************/
class Pracownik
{
protected:
    string imie;

public:
    Pracownik(string noweImie)
    {
        imie = noweImie;
    }

    virtual double wynagrodzenie() = 0;
    virtual string stanowisko() = 0;

    string getImie()
    {
        return imie;
    }

    void wyswietl()
    {
        cout << imie << " (" << stanowisko() << "): " << wynagrodzenie() << " zl" << endl;
    }
};

/********************************************************
 * nazwa klasy: PracownikEtatowy
 * opis klasy: pracownik ze stałą pensją miesięczną
 * pola: pensja - pensja miesięczna w zł
 * autor: <numer zdającego>
 ********************************************************/
class PracownikEtatowy : public Pracownik
{
protected:
    double pensja;

public:
    PracownikEtatowy(string noweImie, double nowaPensja) : Pracownik(noweImie)
    {
        pensja = nowaPensja;
    }

    double wynagrodzenie()
    {
        return pensja;
    }

    string stanowisko()
    {
        return "etat";
    }
};

/********************************************************
 * nazwa klasy: PracownikGodzinowy
 * opis klasy: pracownik opłacany za przepracowane godziny
 * pola: stawka - stawka za godzinę w zł
 *       godziny - liczba przepracowanych godzin
 * autor: <numer zdającego>
 ********************************************************/
class PracownikGodzinowy : public Pracownik
{
private:
    double stawka;
    int godziny;

public:
    PracownikGodzinowy(string noweImie, double nowaStawka, int liczbaGodzin) : Pracownik(noweImie)
    {
        stawka = nowaStawka;
        godziny = liczbaGodzin;
    }

    double wynagrodzenie()
    {
        return stawka * godziny;
    }

    string stanowisko()
    {
        return "godzinowy";
    }
};

/********************************************************
 * nazwa klasy: Kierownik
 * opis klasy: kierownik - pracownik etatowy z dodatkiem kierowniczym
 * pola: dodatek - dodatek kierowniczy w zł
 * autor: <numer zdającego>
 ********************************************************/
class Kierownik : public PracownikEtatowy
{
private:
    double dodatek;

public:
    Kierownik(string noweImie, double nowaPensja, double nowyDodatek) : PracownikEtatowy(noweImie, nowaPensja)
    {
        dodatek = nowyDodatek;
    }

    double wynagrodzenie()
    {
        return PracownikEtatowy::wynagrodzenie() + dodatek;   // parent's version + extra
    }

    string stanowisko()
    {
        return "kierownik";
    }
};

/********************************************************
 * nazwa funkcji: sumaWyplat
 * opis funkcji: sumuje wynagrodzenia wszystkich pracowników
 * parametry: pracownicy - tablica wskaźników na pracowników
 *            n - liczba pracowników
 * zwracany typ i opis: double - suma wynagrodzeń w zł
 * autor: <numer zdającego>
 ********************************************************/
double sumaWyplat(Pracownik *pracownicy[], int n)
{
    double suma = 0;
    for (int i = 0; i < n; i++)
    {
        suma = suma + pracownicy[i]->wynagrodzenie();
    }
    return suma;
}

/********************************************************
 * nazwa funkcji: najwyzszaWyplata
 * opis funkcji: wyszukuje pracownika z najwyższym wynagrodzeniem
 * parametry: pracownicy - tablica wskaźników na pracowników
 *            n - liczba pracowników (co najmniej 1)
 * zwracany typ i opis: int - indeks pracownika z najwyższym wynagrodzeniem
 * autor: <numer zdającego>
 ********************************************************/
int najwyzszaWyplata(Pracownik *pracownicy[], int n)
{
    int najlepszy = 0;
    for (int i = 1; i < n; i++)
    {
        if (pracownicy[i]->wynagrodzenie() > pracownicy[najlepszy]->wynagrodzenie())
        {
            najlepszy = i;
        }
    }
    return najlepszy;
}

int main()
{
    PracownikEtatowy jan("Jan", 5000);
    PracownikGodzinowy ewa("Ewa", 40, 160);
    Kierownik anna("Anna", 7000, 1500);

    const int ILE = 3;
    Pracownik *pracownicy[ILE] = {&jan, &ewa, &anna};

    cout << "Lista plac:" << endl;
    for (int i = 0; i < ILE; i++)
    {
        pracownicy[i]->wyswietl();
    }
    cout << "Suma wyplat: " << sumaWyplat(pracownicy, ILE) << " zl" << endl;
    cout << "Najwyzsza wyplata: " << pracownicy[najwyzszaWyplata(pracownicy, ILE)]->getImie() << endl;
    return 0;
}
