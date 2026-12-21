#ifndef VIZUALIZATOR_H
#define VIZUALIZATOR_H

#include <iostream>
#include <cstring>
#include <conio.h>
#include <stack>
#include "winbgim.h"

using namespace std;

#define MY_DARK_PURPLE COLOR(43, 30, 37)
#define MY_LIGHT_PURPLE COLOR(234, 194, 254)
#define LUNGIME_MAXIMA_FORMULA 200
#define MAX_ISTORIC 100
#define FONT_NORMAL 3
#define FONT_MIC 1

#define CONSTANTA 0
#define VARIABILA 1
#define OPERATOR 2
#define FUNCTIE 3

struct Token {
    char sir[20];
    int lg;
};

struct Culori {
    int culoarePrincipala;
    int culoareSecundara;
    int culoareAuxiliara;
};

struct NodArbore {
    int tip;
    char val[20];
    char limitaJos[20];
    char limitaSus[20];
    struct NodArbore* stanga;
    struct NodArbore* dreapta;
};

struct boundingBox {
    int x, y;
    int width, height;
};

extern bool light;
extern char formula[LUNGIME_MAXIMA_FORMULA];
extern int lungime_formula;
extern int contorFormulaFinala;

extern bool esteFractiePrincipala;
extern bool estePuterePrincipala;

extern int deplasareX;
extern int deplasareY;
extern const int SCROLL_SPEED;

extern char limInputVar[20];
extern char limInputVal[20];

extern Token formula_finala[200];
extern char simboluri[];
extern Culori culori[2];
extern stack<struct NodArbore*> stivaArbore;

extern char istoricMatrice[MAX_ISTORIC][LUNGIME_MAXIMA_FORMULA];
extern int nrElementeIstoric;

int getLatimeParanteza(int inaltime);
int getRazaParantezaX(int inaltime);
bool esteLitera(char c);
bool esteCifra(char c);
bool esteFunctieSimpla(char c[]);
bool esteOperator(char c[]);
bool necesitaParanteze(NodArbore* parinte, NodArbore* copil);
bool esteNumarValid(char* s);
bool esteFormatNumarCorect(char* s);

void salveazaInIstoric();
void Creare_Pagina_Start();
void Pagina_Principala();
void Pagina_Formula();
void Pagina_Help();
void Pagina_Istoric();
void Buton_Dark_And_Light_Mode();
void Buton_Help();
void Buton_Istoric();
void citireText(int x, int y, int lungimeCaseta);
void Scriere_Formula();
bool Sir_Corect_Parantezat(char formula[]);
void afiseazaMesajEroare(char mesajEroare[]);
void construireSir();
bool verificare_Formula();
void citire_PopUp(char* destinatie, char* mesaj, bool doarLitere);

struct NodArbore* creareNod(int tip, char val[]);
void construireArbore();
void eliberareMemorie(struct NodArbore* radacina);
void preordine(struct NodArbore* nod);
int Prioritate_Semne(char op);

boundingBox masoaraNod(NodArbore* nod);
boundingBox deseneazaNod(NodArbore* nod, int x, int y);
int getAxaY(NodArbore* nod);
int getCentruFractie(NodArbore* fractieNod);

void deseneazaRadical(int x, int y, int height, int latimeArgument);
void deseneazaSimbolIntegrala(int x, int y, int height);
void deseneazaSigma(int x, int y, int size);
void deseneazaPi(int x, int y, int size);
void deseneazaParanteza(int x, int argumentY, NodArbore* argument, bool deschisa);
void deseneazaLinieModul(int x, int y, int height);

#endif