#include "vizualizator.h"

bool light = true;
char formula[LUNGIME_MAXIMA_FORMULA] = "";
int lungime_formula;
int contorFormulaFinala;

bool esteFractiePrincipala = true;
bool estePuterePrincipala = true;

int deplasareX = 0;
int deplasareY = 0;
extern const int SCROLL_SPEED = 300;

char limInputVar[20] = "x";
char limInputVal[20] = "0";

Token formula_finala[200];
char simboluri[] = "+-/*^";
Culori culori[2];
stack<struct NodArbore*> stivaArbore;

char istoricMatrice[MAX_ISTORIC][LUNGIME_MAXIMA_FORMULA];
int nrElementeIstoric = 0;

int getLatimeParanteza(int inaltime)
{
    int diametru = inaltime / 6;
    if (diametru < 6) diametru = 6;
    if (diametru > 30) diametru = 30;
    return diametru;
}

int getRazaParantezaX(int inaltime)
{
    return getLatimeParanteza(inaltime) / 2;
}

bool esteLitera(char c)
{
    return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'));
}

bool esteCifra(char c)
{
    return (c >= '0' && c <= '9');
}

bool esteFunctieSimpla(char c[])
{
    return (strcmp(c, "sin") == 0 || strcmp(c, "cos") == 0 || strcmp(c, "tg") == 0 || strcmp(c, "ctg") == 0 ||
        strcmp(c, "arcsin") == 0 || strcmp(c, "arccos") == 0 || strcmp(c, "arctg") == 0 || strcmp(c, "arcctg") == 0 ||
        strcmp(c, "ln") == 0 || strcmp(c, "abs") == 0 || strcmp(c, "rad") == 0 || strcmp(c, "integr") == 0 || strcmp(c, "lim") == 0 || strcmp(c, "lg") == 0 ||
        strcmp(c, "f") == 0 || strcmp(c, "sum") == 0 || strcmp(c, "prod") == 0 || strcmp(c, "g") == 0);
}

bool esteOperator(char c[])
{
    return c[0] == '+' || c[0] == '-' || c[0] == '/' || c[0] == '*' || c[0] == '^' || c[0] == '~';
}

bool necesitaParanteze(NodArbore* parinte, NodArbore* copil)
{
    if (!parinte || !copil) return false;
    if (copil->tip != OPERATOR) return false;
    if (strcmp(copil->val, "~") == 0) return true;

    int pParinte = Prioritate_Semne(parinte->val[0]);
    int pCopil = Prioritate_Semne(copil->val[0]);

    if (pCopil == pParinte && parinte->val[0] == '^') return true;

    if (pCopil < pParinte) return true;

    return false;
}

bool esteNumarValid(char* s)
{
    if (strlen(s) == 0) return false;

    bool punctGasit = false;
    for (int i = 0; i < strlen(s); i++)
        if (!isdigit(s[i]))
            return false;

    return true;
}

bool esteFormatNumarCorect(char* s)
{
    int lg = strlen(s);
    if (lg == 0) return true;

    if (s[0] == '.') return false;

    if (!esteCifra(s[0])) return true;

    if (s[lg - 1] == '.') return false;

    int nrPuncte = 0;
    for (int i = 0; i < lg; i++) {
        if (s[i] == '.') nrPuncte++;
    }
    if (nrPuncte > 1) return false;

    if (s[0] == '0' && lg > 1 && nrPuncte == 0) return false;
    if (s[0] == '0' && lg > 1 && nrPuncte == 1 && s[1] != '.') return false;

    return true;
}

void salveazaInIstoric()
{
    if (strlen(formula) == 0) return;

    if (nrElementeIstoric == MAX_ISTORIC)
    {
        for (int i = 0; i < MAX_ISTORIC - 1; i++)
        {
            strcpy(istoricMatrice[i], istoricMatrice[i + 1]);
        }
        nrElementeIstoric--;
    }

    strcpy(istoricMatrice[nrElementeIstoric], formula);
    nrElementeIstoric++;
}

bool verificare_Formula()
{
    if (contorFormulaFinala == 0) return false;

    for (int i = 0; i < contorFormulaFinala; i++)
    {
        if (!esteFormatNumarCorect(formula_finala[i].sir)) {
            return false;
        }
    }

    if (contorFormulaFinala == 1)
    {
        char* aux = formula_finala[0].sir;
        return esteCifra(aux[0]) || (esteLitera(aux[0]) && formula_finala[0].lg == 1 && (aux[0] != 'f' && aux[0] != 'g'));
    }

    if (formula_finala[0].sir[0] == ')' || formula_finala[contorFormulaFinala - 1].sir[0] == '(' ||
        (esteOperator(formula_finala[0].sir) && formula_finala[0].sir[0] != '-') || esteOperator(formula_finala[contorFormulaFinala - 1].sir)) {
        return false;
    }

    for (int i = 0; i < contorFormulaFinala - 1; i++)
    {
        Token aux = formula_finala[i], urm = formula_finala[i + 1];

        if (esteCifra(aux.sir[0]) || (esteLitera(aux.sir[0]) && aux.lg == 1 && (aux.sir[0] != 'f' && aux.sir[0] != 'g')))
        {
            if (!(esteOperator(urm.sir) || urm.sir[0] == ')'))
                return false;
        }
        else if (esteFunctieSimpla(aux.sir))
        {
            if (urm.sir[0] != '(')
                return false;
        }
        else if (esteOperator(aux.sir))
        {
            if (!(esteCifra(urm.sir[0]) ||
                (esteLitera(urm.sir[0]) && urm.lg == 1) ||
                esteFunctieSimpla(urm.sir) ||
                urm.sir[0] == '('))
                return false;
        }
        else if (aux.sir[0] == '(')
        {
            if (!(esteCifra(urm.sir[0]) ||
                (esteLitera(urm.sir[0]) && urm.lg == 1) ||
                esteFunctieSimpla(urm.sir) ||
                urm.sir[0] == '(' ||
                urm.sir[0] == '-'))
                return false;
        }
        else if (aux.sir[0] == ')')
        {
            if (!(esteOperator(urm.sir) || urm.sir[0] == ')'))
                return false;
        }
        else
        {
            return false;
        }
    }
    return true;
}

void construireSir()
{
    int i = 0;
    while (i < lungime_formula)
    {
        if (esteCifra(formula[i]) == true || formula[i] == '.')
        {
            while (esteCifra(formula[i]) == true || formula[i] == '.')
            {
                formula_finala[contorFormulaFinala].sir[formula_finala[contorFormulaFinala].lg++] = formula[i];
                i++;
            }
            formula_finala[contorFormulaFinala].sir[formula_finala[contorFormulaFinala].lg] = '\0';
            contorFormulaFinala++;
        }
        else if (esteLitera(formula[i]) == true)
        {
            while (esteLitera(formula[i]) == true)
            {
                formula_finala[contorFormulaFinala].sir[formula_finala[contorFormulaFinala].lg++] = formula[i];
                i++;
            }
            formula_finala[contorFormulaFinala].sir[formula_finala[contorFormulaFinala].lg] = '\0';
            contorFormulaFinala++;
        }
        else if (strchr(simboluri, formula[i]) || formula[i] == ')' || formula[i] == '(')
        {
            formula_finala[contorFormulaFinala].sir[formula_finala[contorFormulaFinala].lg++] = formula[i];
            i++;
            formula_finala[contorFormulaFinala].sir[formula_finala[contorFormulaFinala].lg] = '\0';
            contorFormulaFinala++;
        }
        else {
            if (formula[i] == ' ') i++;
            else {
                afiseazaMesajEroare("EROARE: Caracter gresit!");
                Pagina_Principala();
            }
        }
    }
}

void citireText(int x, int y, int lungimeCaseta)
{
    int maxWidth = lungimeCaseta - 12;
    int textHeight = textheight("A");
    bool cursorVisible = true;
    int cursorBlinkCounter = 0;

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    setbkcolor(WHITE);
    setcolor(BLACK);

    while (true)
    {
        cursorBlinkCounter++;

        if (cursorBlinkCounter > 10)
        {
            cursorVisible = !cursorVisible;
            cursorBlinkCounter = 0;
        }

        char* textAfisat = formula;

        if (kbhit())
        {
            char ch = getch();
            bool textChanged = false;

            if (ch == 8 && lungime_formula > 0)
            {
                lungime_formula--;
                textChanged = true;
            }
            else if (ch == 13 || lungime_formula == LUNGIME_MAXIMA_FORMULA)
            {
                break;
            }
            else if (ch >= 32 && ch <= 126)
            {
                if (lungime_formula < LUNGIME_MAXIMA_FORMULA - 1)
                {
                    formula[lungime_formula++] = ch;
                    textChanged = true;
                }
            }

            formula[lungime_formula] = '\0';

            if (textChanged)
            {
                setfillstyle(SOLID_FILL, WHITE);
                bar(x, y, x + maxWidth + 2, y + textHeight + 5);

                setbkcolor(WHITE);
                setcolor(BLACK);

                textAfisat = formula;
                int lungimeTotala = textwidth(formula);

                if (lungimeTotala > maxWidth)
                {
                    int startX = 0;
                    for (int i = 0; i < lungime_formula; i++)
                    {
                        if (textwidth(formula + i) <= maxWidth)
                        {
                            startX = i;
                            break;
                        }
                    }
                    textAfisat = formula + startX;
                }

                outtextxy(x, y, textAfisat);
            }
        }

        int cursorX = 0;
        if (textwidth(formula) < maxWidth)
            cursorX = x + textwidth(formula);
        else
            cursorX = x + maxWidth;

        if (cursorVisible)
        {
            setcolor(BLACK);
            line(cursorX, y, cursorX, y + textHeight);
        }
        else
        {
            setcolor(WHITE);
            line(cursorX, y, cursorX, y + textHeight);
        }

        delay(50);
    }
}

void afiseazaMesajEroare(char mesajEroare[])
{
    bool temp_light = light;

    setcolor(RED);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setbkcolor(culori[temp_light].culoarePrincipala);

    int x = getmaxx() / 2 - 150;
    int y = getmaxy() / 2 + 100;

    setfillstyle(SOLID_FILL, culori[temp_light].culoarePrincipala);
    bar(x - 10, y - 10, x + 310, y + 30);

    outtextxy(x, y, mesajEroare);
    delay(2000);
}

void Scriere_Formula()
{
    cout << "Formula are paranteze incorecte!" << endl;
    afiseazaMesajEroare("EROARE: paranteze incorecte!");
}

void Pagina_Istoric()
{
    int idFereastraPrincipala = getcurrentwindow();
    int windowWidth = 600;
    int windowHeight = 600;
    int idFereastraIstoric = initwindow(windowWidth, windowHeight, "Istoric Formule");
    setcurrentwindow(idFereastraIstoric);

    if (light)
        setbkcolor(MY_LIGHT_PURPLE);
    else
        setbkcolor(MY_DARK_PURPLE);
    cleardevice();

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    if (light)
        setcolor(BLACK);
    else
        setcolor(WHITE);

    outtextxy(20, 10, "Istoric Formule");

    int leftMargin = 20;
    int rightMargin = 20;
    int yCurent = 50;
    int spatiuIntreFormule = 10;
    int inaltimeLinie = textheight("M") + 2;

    struct PozitieFormula
    {
        int yStart;
        int yEnd;
        char text[LUNGIME_MAXIMA_FORMULA];
    } pozitii[MAX_ISTORIC];

    int cntFormuleAfisate = 0;

    if (nrElementeIstoric == 0) {
        outtextxy(20, 100, "Nu exista formule in istoric");
        outtextxy(20, 550, "ESC - inchide");
    }
    else {
        for (int i = nrElementeIstoric - 1; i >= 0; i--)
        {
            if (yCurent > windowHeight - 50) break;

            pozitii[cntFormuleAfisate].yStart = yCurent;
            strcpy(pozitii[cntFormuleAfisate].text, istoricMatrice[i]);

            char numarText[10];
            int numar = cntFormuleAfisate + 1;

            int temp = numar;
            int lungimeNumar = 0;
            char cifre[10];

            while (temp > 0) {
                cifre[lungimeNumar] = '0' + (temp % 10);
                temp /= 10;
                lungimeNumar++;
            }
            for (int j = 0; j < lungimeNumar; j++) {
                numarText[j] = cifre[lungimeNumar - 1 - j];
            }
            numarText[lungimeNumar] = '.';
            numarText[lungimeNumar + 1] = '\0';

            outtextxy(leftMargin, yCurent, numarText);

            int xText = leftMargin + 40;
            int maxTextWidth = windowWidth - xText - rightMargin;
            char* formulaCurenta = istoricMatrice[i];
            int len = strlen(formulaCurenta);

            char linieCurenta[LUNGIME_MAXIMA_FORMULA];
            linieCurenta[0] = '\0';

            for (int k = 0; k < len; k++) {
                int lungimeLinie = strlen(linieCurenta);
                linieCurenta[lungimeLinie] = formulaCurenta[k];
                linieCurenta[lungimeLinie + 1] = '\0';

                if (textwidth(linieCurenta) > maxTextWidth || k == len - 1) {
                    if (strlen(linieCurenta) == 1 || k == len - 1) {
                        outtextxy(xText, yCurent, linieCurenta);
                        yCurent += inaltimeLinie;
                    }
                    else {
                        char ultimCaracter = linieCurenta[strlen(linieCurenta) - 1];
                        linieCurenta[strlen(linieCurenta) - 1] = '\0';

                        outtextxy(xText, yCurent, linieCurenta);
                        yCurent += inaltimeLinie;

                        linieCurenta[0] = ultimCaracter;
                        linieCurenta[1] = '\0';
                    }
                }
            }

            pozitii[cntFormuleAfisate].yEnd = yCurent;
            cntFormuleAfisate++;
            yCurent += spatiuIntreFormule;
        }

        outtextxy(leftMargin, windowHeight - 30, "Click pe formula sau ESC.");
    }

    bool formulaSelectata = false;
    while (!formulaSelectata) {
        if (kbhit()) {
            if (getch() == 27) break;
        }

        if (ismouseclick(WM_LBUTTONDOWN)) {
            int mx, my;
            getmouseclick(WM_LBUTTONDOWN, mx, my);
            for (int i = 0; i < cntFormuleAfisate; i++) {
                if (my >= pozitii[i].yStart && my <= pozitii[i].yEnd) {
                    strcpy(formula, pozitii[i].text);
                    lungime_formula = strlen(formula);
                    formulaSelectata = true;
                    break;
                }
            }
        }
        delay(50);
    }

    closegraph(idFereastraIstoric);
    setcurrentwindow(idFereastraPrincipala);

    if (strlen(formula) > 0) {
        Pagina_Principala();
    }
}

void Pagina_Formula()
{
    setbkcolor(culori[light].culoarePrincipala);
    cleardevice();

    setcolor(culori[light].culoareAuxiliara);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

    esteFractiePrincipala = true;
    estePuterePrincipala = true;
    deplasareX = 0;
    deplasareY = 0;

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    setcolor(RED);
    setbkcolor(WHITE);
    char text[] = "Apasa pe sagetile de pe tastatura pentru a te plimba oriunde pe ecran!";
    outtextxy((getmaxx() - textwidth(text)) / 2, 10, text);

    if (light)
        setbkcolor(MY_LIGHT_PURPLE);
    else
        setbkcolor(MY_DARK_PURPLE);
    setcolor(culori[light].culoareAuxiliara);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

    if (!stivaArbore.empty()) {

        boundingBox totalBox = masoaraNod(stivaArbore.top());

        int ecranWidth = getmaxx();
        int ecranHeight = getmaxy();

        bool tastaApasata = false;

        int startX = (getmaxx() - totalBox.width) / 2 + deplasareX;
        int startY = (getmaxy() - totalBox.height) / 2 + deplasareY;

        deseneazaNod(stivaArbore.top(), startX, startY);

        while (true)
        {
            if (kbhit()) {
                int tasta = getch();
                if (tasta == 27) { salveazaInIstoric(); break; }
                else if (tasta == 75) { deplasareX -= SCROLL_SPEED; tastaApasata = true; }
                else if (tasta == 77) { deplasareX += SCROLL_SPEED; tastaApasata = true; }
                else if (tasta == 72) { deplasareY -= SCROLL_SPEED; tastaApasata = true; }
                else if (tasta == 80) { deplasareY += SCROLL_SPEED; tastaApasata = true; }
                else if (tasta == 32) { deplasareX = 0; deplasareY = 0; tastaApasata = true; }

                if (tastaApasata)
                {
                    cleardevice();
                    startX = (getmaxx() - totalBox.width) / 2 + deplasareX;
                    startY = (getmaxy() - totalBox.height) / 2 + deplasareY;
                    deseneazaNod(stivaArbore.top(), startX, startY);
                    tastaApasata = false;
                }
            }

            delay(50);
        }

        Pagina_Principala();
    }
    getch();
}

void Pagina_Principala()
{
    bool current_light = light;

    setbkcolor(culori[current_light].culoarePrincipala);
    cleardevice();

    Buton_Dark_And_Light_Mode();
    Buton_Help();
    Buton_Istoric();

    char text_caseta[] = "Introduceti formula";
    int xStartCasetaText = 0;
    int yStartCasetaText = getmaxy() / 2 - 50;
    int xStopCasetaText = getmaxx() - 150;
    int yStopCasetaText = getmaxy() / 2 + 50;

    setcolor(culori[current_light].culoareAuxiliara);
    rectangle(xStartCasetaText, yStartCasetaText, xStopCasetaText, yStopCasetaText);

    setfillstyle(SOLID_FILL, WHITE);
    floodfill(xStartCasetaText + 1, yStartCasetaText + 1, culori[current_light].culoareAuxiliara);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    setcolor(LIGHTGRAY);
    setbkcolor(WHITE);

    int textX = xStartCasetaText + 10;
    int textY = (yStartCasetaText + yStopCasetaText - textheight(text_caseta)) / 2;

    if (lungime_formula == 0)
    {
        moveto(textX, textY);
        outtext(text_caseta);
    }
    else {
        setcolor(BLACK);
        outtextxy(textX, textY, formula);
    }

    setcolor(culori[current_light].culoareSecundara);
    rectangle(xStopCasetaText, yStartCasetaText, xStopCasetaText + 150, yStopCasetaText);

    setfillstyle(SOLID_FILL, culori[current_light].culoareSecundara);
    floodfill(xStopCasetaText + 1, yStartCasetaText + 1, culori[current_light].culoareSecundara);

    char textEnter[] = "ENTER";
    setcolor(WHITE);
    setbkcolor(culori[current_light].culoareSecundara);

    int enterTextXmij = xStopCasetaText + (150 - textwidth(textEnter)) / 2;
    int enterTextYmij = yStartCasetaText + (yStopCasetaText - yStartCasetaText - textheight(textEnter)) / 2;

    moveto(enterTextXmij, enterTextYmij);
    outtext(textEnter);

    while (true)
    {
        int x = -1, y = -1;

        while (x == -1 && y == -1)
            getmouseclick(WM_LBUTTONDOWN, x, y);

        int BtnX = getmaxx() - 60;
        int BtnY = 20;
        if (x >= BtnX && x <= BtnX + 40 && y >= BtnY && y <= BtnY + 40) {
            light = !light;
            Pagina_Principala();
            return;
        }
        int HelpBtnX = getmaxx() - 60;
        int HelpBtnY = 70;
        if (x >= HelpBtnX && x <= HelpBtnX + 40 && y >= HelpBtnY && y <= HelpBtnY + 40) {
            Pagina_Help();
        }
        int IstoricBtnX = 10;
        int IstoricBtnY = 20;
        if (x >= IstoricBtnX && x <= IstoricBtnX + 40 && y >= IstoricBtnY && y <= IstoricBtnY + 40) {
            cout << "Buton Istoric apasat!" << endl;
            Pagina_Istoric();
        }

        if (x >= xStopCasetaText && x <= xStopCasetaText + 150 && y >= yStartCasetaText && y <= yStopCasetaText)
        {
            cout << "Ai apasat ENTER" << endl;

            if (Sir_Corect_Parantezat(formula))
            {
                cout << "Formula este corect parantezata!" << endl;
                setcolor(GREEN);
                settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
                setbkcolor(culori[current_light].culoarePrincipala);

                int xMesaj = getmaxx() / 2 - 100;
                int yMesaj = yStopCasetaText + 50;

                setfillstyle(SOLID_FILL, culori[current_light].culoarePrincipala);
                bar(xMesaj - 10, yMesaj - 10, xMesaj + 210, yMesaj + 30);

                outtextxy(xMesaj, yMesaj, "Paranteze corecte!");
                delay(1000);

                light = current_light;

                for (int i = 0; i < contorFormulaFinala; i++)
                    formula_finala[i].lg = 0;
                contorFormulaFinala = 0;

                construireSir();
                for (int i = 0; i < contorFormulaFinala; i++)
                {
                    cout << formula_finala[i].sir << endl;
                }
                if (verificare_Formula())
                {
                    while (!stivaArbore.empty()) stivaArbore.pop();

                    construireArbore();
                    Pagina_Formula();
                }
                else {
                    afiseazaMesajEroare("EROARE: Formula gresita!");
                }
            }
            else {
                cout << "Formula are paranteze incorecte!" << endl;
                Scriere_Formula();

                light = current_light;
            }
        }
        else if (x >= xStartCasetaText && x <= xStopCasetaText && y >= yStartCasetaText && y <= yStopCasetaText)
        {
            cout << "Ai intrat in caseta text" << endl;
            citireText(textX, textY, xStopCasetaText - xStartCasetaText);

            light = current_light;
            Pagina_Principala();
            return;
        }
    }
}

void Pagina_Help()
{
    int idFereastraPrincipala = getcurrentwindow();
    int idFereastraHelp = initwindow(400, 600, "Ajutor formula");
    setcurrentwindow(idFereastraHelp);

    setbkcolor(WHITE);
    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(BLACK);

    int y = 30;
    int lineSpacing = 40;

    outtextxy(20, y, "Operatori: + - * / ^");
    y += lineSpacing;
    outtextxy(20, y, "Functii trigonometrice:");
    y += lineSpacing;
    outtextxy(40, y, "sin(),cos(),tg(),ctg()");
    y += lineSpacing;
    outtextxy(40, y, "arcsin(),arccos(),arctg(),arcctg()");
    y += lineSpacing;
    outtextxy(20, y, "Logaritm zecimal: lg()");
    y += lineSpacing;
    outtextxy(20, y, "Logaritm natural: ln()");
    y += lineSpacing;
    outtextxy(20, y, "Modul: abs()");
    y += lineSpacing;
    outtextxy(20, y, "Radical: rad()");
    y += lineSpacing;
    outtextxy(20, y, "Integrala: integr()");
    y += lineSpacing;
    outtextxy(20, y, "Limita: lim()");
    y += lineSpacing;
    outtextxy(20, y, "Suma: sum()");
    y += lineSpacing;
    outtextxy(20, y, "Produs: prod()");
    y += lineSpacing;
    outtextxy(20, y, "Functii generale: f(), g()");
    y += lineSpacing;
    outtextxy(20, 550, "Apasa orice tasta");
    outtextxy(20, 550 + textheight("A"), "pentru a te intoarce!");

    getch();
    closegraph(idFereastraHelp);
    setcurrentwindow(idFereastraPrincipala);
}

void Creare_Pagina_Start()
{
    setbkcolor(culori[light].culoarePrincipala);
    cleardevice();

    int left = getmaxx() / 2 - 100;
    int top = getmaxy() / 2 - 50;
    int right = getmaxx() / 2 + 100;
    int bottom = getmaxy() / 2 + 50;

    setcolor(culori[light].culoareSecundara);
    rectangle(left, top, right, bottom);

    int cx = (left + right) / 2;
    int cy = (top + bottom) / 2;
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 3);
    setbkcolor(culori[light].culoarePrincipala);
    setcolor(culori[light].culoareSecundara);
    moveto(cx - textwidth("START") / 2, cy - textheight("START") / 2);
    outtext("START");

    Buton_Dark_And_Light_Mode();

    while (true)
    {
        int x = -1, y = -1;

        while (x == -1 && y == -1)
            getmouseclick(WM_LBUTTONDOWN, x, y);

        if (x >= left && x <= right && y >= top && y <= bottom)
        {
            cleardevice();
            Pagina_Principala();
            break;
        }

        int BtnX = getmaxx() - 60;
        int BtnY = 20;

        if (x >= BtnX && x <= BtnX + 40 && y >= BtnY && y <= BtnY + 40)
        {
            light = !light;
            Creare_Pagina_Start();
            return;
        }
    }
}

void Buton_Help()
{
    int BtnX = getmaxx() - 60;
    int BtnY = 70;

    setfillstyle(SOLID_FILL, LIGHTGRAY);
    fillellipse(BtnX + 20, BtnY + 20, 20, 20);

    setcolor(DARKGRAY);
    circle(BtnX + 20, BtnY + 20, 20);

    setcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    setbkcolor(LIGHTGRAY);

    char intrebare[] = "?";
    int textW = textwidth(intrebare);
    int textH = textheight(intrebare);
    int textX = BtnX + 20 - textW / 2;
    int textY = BtnY + 20 - textH / 2;

    outtextxy(textX, textY, intrebare);
}

void Buton_Istoric()
{
    int BtnX = 10;
    int BtnY = 20;

    setfillstyle(SOLID_FILL, culori[light].culoareSecundara);
    bar(BtnX, BtnY, BtnX + 40, BtnY + 40);

    setcolor(culori[light].culoareSecundara);
    rectangle(BtnX, BtnY, BtnX + 40, BtnY + 40);

    setcolor(culori[!light].culoareAuxiliara);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    setbkcolor(culori[light].culoareSecundara);

    char istoric[] = "H";
    int textW = textwidth(istoric);
    int textH = textheight(istoric);
    int textX = BtnX + 20 - textW / 2;
    int textY = BtnY + 20 - textH / 2;

    outtextxy(textX, textY, istoric);
}

void Buton_Dark_And_Light_Mode()
{
    int BtnX = getmaxx() - 60;
    int BtnY = 20;

    if (light)
    {
        setfillstyle(SOLID_FILL, COLOR(255, 184, 28));
        fillellipse(BtnX + 20, BtnY + 20, 20, 20);

        setfillstyle(SOLID_FILL, culori[light].culoarePrincipala);
        fillellipse(BtnX + 15, BtnY + 20, 15, 15);
    }
    else {
        setfillstyle(SOLID_FILL, YELLOW);
        fillellipse(BtnX + 20, BtnY + 20, 20, 20);
    }
}

bool Sir_Corect_Parantezat(char formula[])
{
    stack<char> S;

    int lg = strlen(formula);

    for (int i = 0; i < lg; i++)
    {
        if (formula[i] == '(')
            S.push('(');
        else if (formula[i] == ')')
        {
            if (S.empty())
                return false;
            S.pop();
        }
    }

    return S.empty();
}

struct NodArbore* creareNod(int tip, char val[])
{
    struct NodArbore* nod = (struct NodArbore*)malloc(sizeof(struct NodArbore));

    nod->tip = tip;
    strcpy(nod->val, val);
    nod->limitaJos[0] = '\0';
    nod->limitaSus[0] = '\0';
    nod->stanga = NULL;
    nod->dreapta = NULL;

    return nod;
}

void citire_PopUp(char* destinatie, char* mesaj, bool doarLitere)
{
    while (kbhit()) getch();

    int w = 550, h = 150;
    int x = (getmaxx() - w) / 2;
    int y = (getmaxy() - h) / 2;

    int vechiCuloare = getcolor();
    int vechiBk = getbkcolor();

    setfillstyle(SOLID_FILL, LIGHTGRAY);
    setbkcolor(LIGHTGRAY);
    setcolor(BLACK);
    bar(x, y, x + w, y + h);
    rectangle(x, y, x + w, y + h);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(x + 20, y + 20, (char*)mesaj);

    setfillstyle(SOLID_FILL, WHITE);
    bar(x + 20, y + 60, x + w - 20, y + 100);
    rectangle(x + 20, y + 60, x + w - 20, y + 100);

    char textIntrodus[20] = "";
    int idx = 0;

    while (true)
    {
        setbkcolor(WHITE);
        setcolor(BLACK);
        outtextxy(x + 25, y + 70, textIntrodus);

        if (kbhit())
        {
            char c = getch();

            if (c == 13)
            {
                if (doarLitere == true)
                {
                    if ((strlen(textIntrodus) == 1 && isalpha(textIntrodus[0])))
                    {
                        break;
                    }
                    else
                    {
                        setbkcolor(LIGHTGRAY);
                        setcolor(RED);
                        outtextxy(x + 20, y + 110, "Doar o litera");
                        delay(1500);

                        setfillstyle(SOLID_FILL, LIGHTGRAY);
                        bar(x + 20, y + 110, x + w, y + 140);
                        continue;
                    }
                }
                else
                {
                    if (esteNumarValid(textIntrodus) || (strlen(textIntrodus) == 1 && isalpha(textIntrodus[0])))
                    {
                        break;
                    }
                    else
                    {
                        setbkcolor(LIGHTGRAY);
                        setcolor(RED);
                        outtextxy(x + 20, y + 110, "Doar un numar din N sau o litera");
                        delay(1500);

                        setfillstyle(SOLID_FILL, LIGHTGRAY);
                        bar(x + 20, y + 110, x + w, y + 140);
                        continue;
                    }
                    break;
                }
            }

            if (c == 27) break;

            if (c == 8)
            {
                if (idx > 0) {
                    textIntrodus[--idx] = '\0';
                    setfillstyle(SOLID_FILL, WHITE);
                    bar(x + 20, y + 60, x + w - 20, y + 100);
                    rectangle(x + 20, y + 60, x + w - 20, y + 100);
                }
            }
            else if (c >= 32 && c <= 126 && idx < 15)
            {
                textIntrodus[idx++] = c;
                textIntrodus[idx] = '\0';
            }
        }
        delay(30);
    }
    strcpy(destinatie, textIntrodus);

    if (light) setfillstyle(SOLID_FILL, culori[1].culoarePrincipala);
    else setfillstyle(SOLID_FILL, culori[0].culoarePrincipala);
    bar(x, y, x + w, y + h);

    setcolor(vechiCuloare);
    setbkcolor(vechiBk);
}

void construireArbore()
{
    stack<struct NodArbore*> stivaOp;
    char postfix[400][20];
    int postfixContor = 0;
    char token[20];

    for (int i = 0; i < contorFormulaFinala; i++)
    {
        strcpy(token, formula_finala[i].sir);
        if (strcmp(token, "-") == 0)
        {
            if (i == 0 || strcmp(formula_finala[i - 1].sir, "(") == 0 || esteOperator(formula_finala[i - 1].sir)) {
                strcpy(token, "~");
            }
        }

        if ((esteCifra(token[0])) || (esteLitera(token[0]) && !esteFunctieSimpla(token))) {
            strcpy(postfix[postfixContor], token);
            postfixContor++;
        }
        else if (esteFunctieSimpla(token))
        {
            struct NodArbore* funcNode = creareNod(FUNCTIE, token);
            stivaOp.push(funcNode);
        }
        else if (strcmp(token, "(") == 0) {
            struct NodArbore* parNode = creareNod(OPERATOR, "(");
            stivaOp.push(parNode);
        }
        else if (strcmp(token, ")") == 0)
        {
            while (!stivaOp.empty() && strcmp(stivaOp.top()->val, "(") != 0)
            {
                strcpy(postfix[postfixContor], stivaOp.top()->val);
                postfixContor++;

                free(stivaOp.top());
                stivaOp.pop();
            }

            if (!stivaOp.empty() && strcmp(stivaOp.top()->val, "(") == 0)
            {
                free(stivaOp.top());
                stivaOp.pop();
            }

            if (!stivaOp.empty() && stivaOp.top()->tip == FUNCTIE)
            {
                strcpy(postfix[postfixContor], stivaOp.top()->val);
                postfixContor++;

                free(stivaOp.top());
                stivaOp.pop();
            }
        }
        else if (esteOperator(token))
        {
            char op = token[0];

            while (!stivaOp.empty() && esteOperator(stivaOp.top()->val))
            {
                int pTop = Prioritate_Semne(stivaOp.top()->val[0]);
                int pCurent = Prioritate_Semne(op);

                bool scoate = false;

                if (pTop > pCurent)
                {
                    scoate = true;
                }
                else if (pTop == pCurent)
                {
                    if (op == '/' || op == '^')
                        scoate = false;
                    else
                        scoate = true;
                }

                if (scoate)
                {
                    strcpy(postfix[postfixContor], stivaOp.top()->val);
                    postfixContor++;

                    free(stivaOp.top());
                    stivaOp.pop();
                }
                else
                {
                    break;
                }
            }

            struct NodArbore* opNode = creareNod(OPERATOR, token);
            stivaOp.push(opNode);
        }
    }

    while (!stivaOp.empty())
    {
        if (strcmp(stivaOp.top()->val, "(") != 0)
        {
            strcpy(postfix[postfixContor], stivaOp.top()->val);
            postfixContor++;
        }
        free(stivaOp.top());
        stivaOp.pop();
    }

    while (stivaOp.empty() != 1)
    {
        strcpy(postfix[postfixContor], stivaOp.top()->val);

        postfixContor++;
        free(stivaOp.top());
    }

    for (int i = 0; i < postfixContor; i++)
    {
        strcpy(token, postfix[i]);

        if (esteFunctieSimpla(token))
        {
            struct NodArbore* nod = creareNod(FUNCTIE, token);

            if (strcmp(token, "integr") == 0)
            {
                citire_PopUp(nod->limitaJos, "Limita jos (integr):", false);
                citire_PopUp(nod->limitaSus, "Limita sus (integr):", false);
            }
            if (strcmp(token, "lim") == 0)
            {
                citire_PopUp(nod->limitaJos, "Variabila (ex: x):", true);
                citire_PopUp(nod->limitaSus, "Tinde catre (ex: 0/n):", false);
            }
            if (strcmp(token, "sum") == 0)
            {
                char sir[10];
                citire_PopUp(nod->limitaJos, "Variabila suma (ex: i):", true);
                strcpy(nod->limitaJos + strlen(nod->limitaJos), "=");

                citire_PopUp(sir, "De la (ex: 1):", false);
                strcpy(nod->limitaJos + strlen(nod->limitaJos), sir);

                citire_PopUp(nod->limitaSus, "Pana la (ex: n):", false);
            }
            if (strcmp(token, "prod") == 0)
            {
                char sir[10];
                citire_PopUp(nod->limitaJos, "Variabila produs (ex: i):", true);
                strcpy(nod->limitaJos + strlen(nod->limitaJos), "=");

                citire_PopUp(sir, "De la (ex: 1):", false);
                strcpy(nod->limitaJos + strlen(nod->limitaJos), sir);

                citire_PopUp(nod->limitaSus, "Pana la (ex: n):", false);
            }
            if (strcmp(token, "rad") == 0)
            {
                citire_PopUp(nod->limitaJos, "Ordin radical (ex: 3):", false);
            }

            if (stivaArbore.empty() == 1)
                nod->dreapta = NULL;
            else
            {
                nod->dreapta = stivaArbore.top();
                stivaArbore.pop();
            }
            stivaArbore.push(nod);
        }
        else if (strcmp(token, "~") == 0)
        {
            struct NodArbore* nod = creareNod(OPERATOR, "~");
            nod->dreapta = stivaArbore.top();
            stivaArbore.pop();
            nod->stanga = NULL;
            stivaArbore.push(nod);
        }
        else if (esteOperator(token))
        {
            struct NodArbore* nod = creareNod(OPERATOR, token);
            if (stivaArbore.empty() == 1)
                nod->dreapta = NULL;
            else
            {
                nod->dreapta = stivaArbore.top();
                stivaArbore.pop();
            }
            if (stivaArbore.empty() == 1)
                nod->stanga = NULL;
            else
            {
                nod->stanga = stivaArbore.top();
                stivaArbore.pop();
            }

            stivaArbore.push(nod);
        }
        else
        {
            int tip = CONSTANTA;
            if (token[0] >= 'a' && token[0] <= 'z' && strlen(token) == 1)
                tip = VARIABILA;

            struct NodArbore* nod = creareNod(tip, token);
            stivaArbore.push(nod);
        }
    }
    preordine(stivaArbore.top());
}

void eliberareMemorie(struct NodArbore* radacina)
{
    if (radacina == NULL) return;
    eliberareMemorie(radacina->stanga);
    eliberareMemorie(radacina->dreapta);
    eliberareMemorie(radacina);
}

void preordine(struct NodArbore* nod)
{
    if (nod == NULL)
        return;
    cout << nod->val << " , ";
    preordine(nod->stanga);
    preordine(nod->dreapta);
}

int Prioritate_Semne(char op)
{
    if (op == '~') return 5;
    if (op == '^') return 4;
    if (op == '*' || op == '/') return 3;
    if (op == '+' || op == '-') return 2;
    return 1;
}

boundingBox masoaraNod(NodArbore* nod)
{
    if (nod == NULL) return { 0, 0, 0, 0 };

    if (nod->tip == CONSTANTA || nod->tip == VARIABILA)
    {
        int w = textwidth(nod->val);
        int h = textheight(nod->val);
        return { 0, 0, w, h };
    }
    else if (strcmp(nod->val, "~") == 0)
    {
        bool par = necesitaParanteze(nod, nod->dreapta);
        boundingBox argument = masoaraNod(nod->dreapta);
        int widthMinus = textwidth("-");

        int totalWidth = widthMinus + 2 + argument.width;
        if (par) {
            int latimePar = getLatimeParanteza(argument.height);
            totalWidth += latimePar * 2 + 6;
        }
        return { 0, 0, totalWidth, argument.height };
    }
    else if (strcmp(nod->val, "lim") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int limWidth = textwidth("lim");

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        int subWidth = textwidth(nod->limitaJos) + textwidth("->") + textwidth(nod->limitaSus);
        int subHeight = textheight("A");
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int BoxWidth = max(limWidth, subWidth);
        int widthParanteza = getLatimeParanteza(argument.height);

        int totalWidth = BoxWidth + 10 + widthParanteza * 2 + 20 + argument.width;

        int axaArg = getAxaY(nod->dreapta);
        int axaLim = textheight("lim") / 2;
        int maxAxa = max(axaArg, axaLim);

        int bottomLimDist = (textheight("lim") / 2) + subHeight + 5;
        int bottomArgDist = argument.height - axaArg;

        int totalHeight = maxAxa + max(bottomLimDist, bottomArgDist);

        return { 0, 0, totalWidth, totalHeight };
    }
    else if (strcmp(nod->val, "sum") == 0 || strcmp(nod->val, "prod") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int symbolHeight = max(argument.height, 40);
        int symbolWidth = symbolHeight / 2;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        int widthJos = textwidth(nod->limitaJos);
        int widthSus = textwidth(nod->limitaSus);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int maxLim = max(widthJos, widthSus);

        int widthParanteza = getLatimeParanteza(argument.height);

        int totalWidth = max(symbolWidth, maxLim) + widthParanteza * 2 + argument.width + 30;
        int inaltimeLimite = 30;
        int totalHeight = max(symbolHeight + inaltimeLimite, argument.height);

        return { 0, 0, totalWidth, totalHeight };
    }
    else if (strcmp(nod->val, "integr") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int symbolWidth = 22;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        int widthJos = textwidth(nod->limitaJos);
        int widthSus = textwidth(nod->limitaSus);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int maxLim = max(widthJos, widthSus);
        int extraSpace = (maxLim > 15) ? (maxLim - 15) : 0;

        int dxWidth = textwidth("dx");
        int totalWidth = symbolWidth + extraSpace + argument.width + dxWidth + 30;
        int totalHeight = argument.height;
        if (argument.height <= textheight("A") * 1.5)
            totalHeight = totalHeight * 3;
        else
            totalHeight = totalHeight + 20;

        if (totalHeight < 50) totalHeight = 50;

        return { 0, 0, totalWidth, totalHeight };
    }
    else if (strcmp(nod->val, "/") == 0)
    {
        boundingBox sus = masoaraNod(nod->stanga);
        boundingBox jos = masoaraNod(nod->dreapta);

        int spatiuVertical = 6;
        int linieHeight = 2;

        int inaltimeNumarator = sus.height;
        int inaltimeNumitor = jos.height;

        int width = max(sus.width, jos.width);

        int totalHeight = inaltimeNumarator + spatiuVertical + linieHeight + spatiuVertical + inaltimeNumitor + 3;

        return { 0, 0, width, totalHeight };
    }
    else if (strcmp(nod->val, "^") == 0)
    {
        bool parBaza = necesitaParanteze(nod, nod->stanga);

        if (!estePuterePrincipala) {
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        }
        boundingBox baza = masoaraNod(nod->stanga);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        boundingBox exponent = masoaraNod(nod->dreapta);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int totalWidth = baza.width + exponent.width;

        if (parBaza) {
            int latimePar = getLatimeParanteza(baza.height);
            totalWidth += latimePar * 2 + 6;
        }

        bool exponentEsteFractie = (nod->dreapta && strcmp(nod->dreapta->val, "/") == 0);

        int offsetExponent;
        if (exponentEsteFractie) {
            offsetExponent = exponent.height * 2 / 3;
        }
        else {
            offsetExponent = exponent.height / 2;
        }

        int totalHeight = baza.height + offsetExponent;

        return { 0, 0, totalWidth, totalHeight };
    }
    else if (nod->tip == OPERATOR)
    {
        boundingBox stanga = masoaraNod(nod->stanga);
        boundingBox dreapta = masoaraNod(nod->dreapta);

        bool parSt = necesitaParanteze(nod, nod->stanga);
        bool parDr = necesitaParanteze(nod, nod->dreapta);

        int spatiu = 0;

        spatiu += stanga.width;

        if (parSt) {
            int latimePar = getLatimeParanteza(stanga.height);
            spatiu += latimePar * 2 + 10;
        }

        spatiu += textwidth(nod->val) + 5;

        spatiu += dreapta.width;
        if (parDr) {
            int latimePar = getLatimeParanteza(dreapta.height);
            spatiu += latimePar * 2 + 10;
        }

        int totalHeight = max(stanga.height, dreapta.height);
        return { 0, 0, spatiu + 10, totalHeight };
    }
    else if (strcmp(nod->val, "abs") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);

        int funcWidth = textwidth(nod->val);
        int totalHeight = max(textheight(nod->val), argument.height);
        int grosimeLinie = 3;
        int totalWidth = 2 * grosimeLinie + argument.width;
        return { 0, 0, totalWidth, totalHeight };
    }
    else if (strcmp(nod->val, "rad") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);

        int radicalWidth = 12;
        int totalWidth = radicalWidth + argument.width + 20;
        int totalHeight = argument.height + 10;

        return { 0, 0, totalWidth, totalHeight };
    }
    else if (nod->tip == FUNCTIE)
    {
        boundingBox argument = masoaraNod(nod->dreapta);

        int funcWidth = textwidth(nod->val);

        int parantezaHeight = argument.height;

        int widthParanteza = getLatimeParanteza(argument.height);

        int totalWidth = funcWidth + widthParanteza * 2 + argument.width;
        int totalHeight = max(textheight(nod->val), argument.height);
        return { 0, 0, totalWidth, totalHeight };
    }
    return { 0, 0, 0, 0 };
}

int getAxaY(NodArbore* nod)
{
    if (!nod) return 0;

    if (nod->tip == CONSTANTA || nod->tip == VARIABILA)
        return textheight(nod->val) / 2;

    if (strcmp(nod->val, "/") == 0)
    {
        boundingBox susBox = masoaraNod(nod->stanga);
        int spatiuVertical = 6;
        int jumatateGrosimeLinie = 1;
        return susBox.height + spatiuVertical + jumatateGrosimeLinie;
    }

    if (strcmp(nod->val, "integr") == 0)
        return masoaraNod(nod).height / 2;

    if (strcmp(nod->val, "^") == 0)
    {
        boundingBox exponentBox = masoaraNod(nod->dreapta);
        return exponentBox.height / 2 + getAxaY(nod->stanga);
    }
    if (nod->tip == OPERATOR)
    {
        int axaStanga = getAxaY(nod->stanga);
        int axaDreapta = getAxaY(nod->dreapta);
        return max(axaStanga, axaDreapta);
    }
    if (nod->tip == FUNCTIE || strcmp(nod->val, "abs") == 0 || strcmp(nod->val, "rad") == 0)
        return masoaraNod(nod).height / 2;

    if (strcmp(nod->val, "lim") == 0)
    {
        int axaArg = getAxaY(nod->dreapta);
        int axaLimText = textheight("lim") / 2;
        return max(axaArg, axaLimText);
    }
    if (strcmp(nod->val, "sum") == 0 || strcmp(nod->val, "prod") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int symbolHeight = max(argument.height, 40);
        return (symbolHeight + 30) / 2;
    }

    return getAxaY(nod->dreapta);
}

void deseneazaParanteza(int x, int argumentY, NodArbore* argument, bool deschisa)
{
    boundingBox b = masoaraNod(argument);
    int inaltime = b.height;
    int centruY = argumentY + inaltime / 2;

    int razaX = getRazaParantezaX(inaltime);
    int razaY = inaltime / 2;

    setlinestyle(SOLID_LINE, 0, 2);

    if (deschisa)
    {
        ellipse(x, centruY, 90, 270, razaX, razaY);
    }
    else
    {
        ellipse(x, centruY, 270, 90, razaX, razaY);
    }

    setlinestyle(SOLID_LINE, 0, 1);
}

int getCentruFractie(NodArbore* fractieNod)
{
    if (!fractieNod || strcmp(fractieNod->val, "/") != 0) return 0;

    boundingBox susBox = masoaraNod(fractieNod->stanga);
    boundingBox josBox = masoaraNod(fractieNod->dreapta);
    int spatiuVertical = 6;
    int linieHeight = 2;

    int totalHeight = susBox.height + spatiuVertical + linieHeight + spatiuVertical + josBox.height;

    return totalHeight / 2;
}

boundingBox deseneazaNod(NodArbore* nod, int x, int y)
{
    if (nod == NULL) return { x, y, 0, 0 };
    boundingBox box = { x, y, 0, 0 };

    if (nod->tip == CONSTANTA || nod->tip == VARIABILA)
    {
        outtextxy(x, y, nod->val);
        box.width = textwidth(nod->val);
        box.height = textheight(nod->val);
    }
    else if (strcmp(nod->val, "~") == 0)
    {
        bool par = necesitaParanteze(nod, nod->dreapta);
        boundingBox argument = masoaraNod(nod->dreapta);

        int axa = getAxaY(nod->dreapta);

        int lungimeMinus = 10;
        int grosimeLinie = 1;
        int minusY = y + axa;

        setlinestyle(SOLID_LINE, 0, grosimeLinie);
        line(x, minusY, x + lungimeMinus, minusY);
        setlinestyle(SOLID_LINE, 0, 1);

        int currentX = x + lungimeMinus + 5;

        if (par)
        {
            int razaX = getRazaParantezaX(argument.height);
            deseneazaParanteza(currentX + razaX, y, nod->dreapta, true);
            currentX += razaX * 2 + 3;
        }

        boundingBox copilDesenat = deseneazaNod(nod->dreapta, currentX, y);

        currentX += copilDesenat.width;

        if (par) {
            int razaX = getRazaParantezaX(argument.height);
            deseneazaParanteza(currentX + razaX, y, nod->dreapta, false);
            currentX += razaX * 2 + 3;
        }

        box.x = x;
        box.y = y;
        box.width = currentX - x;
        box.height = argument.height;
    }
    else if (strcmp(nod->val, "sum") == 0 || strcmp(nod->val, "prod") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int symbolHeight = max(argument.height, 40);
        int symbolWidth = symbolHeight / 2;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        int susWidth = textwidth(nod->limitaSus);
        int josWidth = textwidth(nod->limitaJos);
        int maxWidth = max(susWidth, josWidth);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int colWidth = max(symbolWidth, maxWidth);
        int inaltimeLimite = 30;
        int totalSymbolBlockHeight = symbolHeight + inaltimeLimite;

        int centerSymbolBlockY = y + totalSymbolBlockHeight / 2;
        int symbolY = centerSymbolBlockY - symbolHeight / 2;

        if (strcmp(nod->val, "sum") == 0)
            deseneazaSigma(x + (colWidth - symbolWidth) / 2, symbolY, symbolHeight);
        else
            deseneazaPi(x + (colWidth - symbolWidth) / 2 + symbolHeight / 8, symbolY, symbolHeight), x += symbolHeight / 8, box.width = symbolHeight / 8;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

        int susY = symbolY - 15;
        int susX = x + (colWidth - susWidth) / 2;
        outtextxy(susX, susY, nod->limitaSus);

        int josY = symbolY + symbolHeight + 5;
        int josX = x + (colWidth - josWidth) / 2;
        outtextxy(josX, josY, nod->limitaJos);

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int widthParanteza = getLatimeParanteza(argument.height);
        int parantezaDeschisaX = x + colWidth + widthParanteza;
        int ParArgY = centerSymbolBlockY - argument.height / 2;

        deseneazaParanteza(parantezaDeschisaX, ParArgY, nod->dreapta, true);

        int argX = parantezaDeschisaX + 5;
        boundingBox argBox = deseneazaNod(nod->dreapta, argX, ParArgY);

        int parantezaInchisaX = argX + argument.width + 15;
        deseneazaParanteza(parantezaInchisaX, ParArgY, nod->dreapta, false);

        box.x = x;
        box.y = y;
        box.width += colWidth + widthParanteza * 2 + 20 + argument.width;
        box.height = max(totalSymbolBlockHeight, argument.height);
    }
    else if (strcmp(nod->val, "lim") == 0)
    {
        char textSubscript[50];
        strcpy(textSubscript, nod->limitaJos);
        strcat(textSubscript, "->");
        strcat(textSubscript, nod->limitaSus);

        int widthLimita = textwidth(nod->val);
        int heightLimita = textheight(nod->val);

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        int widthSubscript = textwidth(textSubscript);
        int heightSubscript = textheight("A");
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        boundingBox argumentBox = masoaraNod(nod->dreapta);
        int widthParanteza = getLatimeParanteza(argumentBox.height);
        int argumentHeight = argumentBox.height;

        int limBlockHeight = heightLimita + heightSubscript + 2;
        int totalLimBlockHeight = max(limBlockHeight, argumentHeight);
        int limBlockCenterY = y + totalLimBlockHeight / 2;

        int yLim = limBlockCenterY - heightLimita / 2;
        int argY = limBlockCenterY - argumentHeight / 2;

        int BoxWidth = max(widthSubscript, widthLimita);

        int xLim = x + (BoxWidth - widthLimita) / 2;
        outtextxy(xLim, yLim, nod->val);
        int xSubscript = x + (BoxWidth - widthSubscript) / 2;
        int ySubscript = yLim + heightLimita - 2;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(xSubscript, ySubscript, textSubscript);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        deseneazaParanteza(x + BoxWidth + widthParanteza + 5, argY, nod->dreapta, true);

        int argX = x + BoxWidth + 10 + widthParanteza;
        boundingBox argumentDesenat = deseneazaNod(nod->dreapta, argX, argY);

        deseneazaParanteza(argX + argumentDesenat.width + 5, argY, nod->dreapta, false);

        box.x = x;
        box.y = y;
        box.width = BoxWidth + widthParanteza * 2 + 15 + argumentBox.width + 15;

        int bottomLim = ySubscript + heightSubscript;
        int bottomArg = argY + argumentHeight;
        box.height = max(bottomLim, bottomArg) - y;
    }
    else if (strcmp(nod->val, "integr") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int totalHeight = argument.height + 10;
        if (totalHeight < 50) totalHeight = 50;

        if (argument.height < 30) {
            totalHeight = max(50, argument.height * 2);
        }

        int symbolWidth = 22;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        int widthJos = textwidth(nod->limitaJos);
        int widthSus = textwidth(nod->limitaSus);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int maxLim = max(widthJos, widthSus);
        int extraSpace = (maxLim > 15) ? (maxLim - 15) : 0;

        int symbolY = y;
        deseneazaSimbolIntegrala(x, symbolY, totalHeight);

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(x + 12, symbolY - 5, nod->limitaSus);
        outtextxy(x + 12, symbolY + totalHeight - 5, nod->limitaJos);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        int argY = symbolY + (totalHeight - argument.height) / 2;

        boundingBox argumentDesenat = deseneazaNod(nod->dreapta, x + symbolWidth + extraSpace + 4, argY);

        outtextxy(x + symbolWidth + extraSpace + 4 + argumentDesenat.width + 4, symbolY + (totalHeight - textheight("dx")) / 2, "dx");

        box.x = x;
        box.y = symbolY;
        box.width = symbolWidth + extraSpace + 4 + argumentDesenat.width + 4 + textwidth("dx");
        box.height = totalHeight;

        return box;
    }
    else if (strcmp(nod->val, "/") == 0)
    {
        boundingBox susBox = masoaraNod(nod->stanga);
        boundingBox josBox = masoaraNod(nod->dreapta);

        int spatiuVertical = 6;
        int linieHeight = 2;

        int spatiu = 10;

        int maxWidth = max(susBox.width, josBox.width) + 2 * spatiu;

        bool stareAnterioara = esteFractiePrincipala;

        if (esteFractiePrincipala)
            esteFractiePrincipala = false;
        else
            maxWidth -= 2 * spatiu;

        bool numitorAreExponentFractie = false;
        if (nod->dreapta && nod->dreapta->tip == OPERATOR && strcmp(nod->dreapta->val, "^") == 0)
        {
            if (nod->dreapta->dreapta && strcmp(nod->dreapta->dreapta->val, "/") == 0)
            {
                numitorAreExponentFractie = true;
            }
        }

        int ajustareNumarator = 0;
        if (numitorAreExponentFractie)
        {
            ajustareNumarator = textheight("A") / 3;
        }

        int xNumarator = x + (maxWidth - susBox.width) / 2;
        int yNumarator = y + ajustareNumarator;
        deseneazaNod(nod->stanga, xNumarator, yNumarator);

        int yLinie = yNumarator + susBox.height + spatiuVertical;

        setlinestyle(SOLID_LINE, 0, 2);
        line(x, yLinie, x + maxWidth, yLinie);
        setlinestyle(SOLID_LINE, 0, 1);

        int xNumitor = x + (maxWidth - josBox.width) / 2;
        int yNumitor = yLinie + linieHeight + spatiuVertical;
        deseneazaNod(nod->dreapta, xNumitor, yNumitor);

        esteFractiePrincipala = stareAnterioara;

        box.width = maxWidth;
        box.height = susBox.height + ajustareNumarator + 2 * spatiuVertical + linieHeight + josBox.height + 2 * spatiu;
    }
    else if (strcmp(nod->val, "^") == 0)
    {
        bool parBaza = necesitaParanteze(nod, nod->stanga);

        bool stareAnterioara = estePuterePrincipala;

        if (!estePuterePrincipala)
        {
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        }

        boundingBox bazaBox = masoaraNod(nod->stanga);

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        boundingBox exponentBox = masoaraNod(nod->dreapta);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        bool exponentEsteFractie = (nod->dreapta && strcmp(nod->dreapta->val, "/") == 0);

        int offsetExponent;
        int yExponent;
        int yBaza;

        if (exponentEsteFractie)
        {
            int centruFractie = getCentruFractie(nod->dreapta);
            offsetExponent = centruFractie;
            yExponent = y;
            yBaza = y + offsetExponent;
        }
        else
        {
            offsetExponent = exponentBox.height / 2;
            yExponent = y;
            yBaza = y + offsetExponent;
        }

        int currentX = x;

        if (parBaza)
        {
            int razaX = getRazaParantezaX(bazaBox.height);
            deseneazaParanteza(currentX + razaX, yBaza, nod->stanga, true);
            currentX += razaX * 2 + 3;
        }

        if (!estePuterePrincipala)
        {
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        }
        boundingBox baza = deseneazaNod(nod->stanga, currentX, yBaza);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        currentX += baza.width;

        if (parBaza)
        {
            int razaX = getRazaParantezaX(bazaBox.height);
            deseneazaParanteza(currentX + razaX, yBaza, nod->stanga, false);
            currentX += razaX * 2 + 3;
        }

        estePuterePrincipala = false;
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

        if (exponentEsteFractie)
        {
            boundingBox exponentDesenat = deseneazaNod(nod->dreapta, currentX, yExponent);
        }
        else {
            deseneazaNod(nod->dreapta, currentX, yExponent);
        }
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        estePuterePrincipala = stareAnterioara;

        box.width = currentX + exponentBox.width - x;
        if (exponentEsteFractie)
        {
            int totalInaltime = max(yBaza + baza.height - y, exponentBox.height);
            box.height = totalInaltime;
            box.width += 10;
        }
        else {
            box.height = baza.height + offsetExponent;
        }
        box.x = x;
        box.y = y;
    }
    else if (nod->tip == OPERATOR)
    {
        bool parSt = necesitaParanteze(nod, nod->stanga);
        bool parDr = necesitaParanteze(nod, nod->dreapta);

        if (nod->dreapta && nod->dreapta->tip == OPERATOR)
        {
            if (strcmp(nod->val, "-") == 0)
            {
                if (strcmp(nod->dreapta->val, "+") == 0 || strcmp(nod->dreapta->val, "-") == 0)
                {
                    parDr = true;
                }
            }
        }

        boundingBox stMas = masoaraNod(nod->stanga);
        boundingBox drMas = masoaraNod(nod->dreapta);

        int axSt = getAxaY(nod->stanga);
        int axDr = getAxaY(nod->dreapta);
        int maxAxa = max(axSt, axDr);
        int opH = textheight(nod->val);
        if (opH / 2 > maxAxa) maxAxa = opH / 2;

        int ySt = y + (maxAxa - axSt);
        int yDr = y + (maxAxa - axDr);

        int curX = x;

        if (parSt)
        {
            int razaX = getRazaParantezaX(stMas.height);

            deseneazaParanteza(curX + razaX, ySt, nod->stanga, true);
            curX += razaX * 2 + 5;
        }

        boundingBox st = deseneazaNod(nod->stanga, curX, ySt);
        curX += st.width;

        if (parSt)
        {
            int razaX = getRazaParantezaX(stMas.height);
            deseneazaParanteza(curX + razaX, ySt, nod->stanga, false);
            curX += razaX * 2 + 5;
        }

        int yOp = y + maxAxa - opH / 2;
        if (nod->val[0] == '+' || nod->val[0] == '-') yOp -= 2;

        outtextxy(curX, yOp, nod->val);
        curX += textwidth(nod->val) + 5;

        if (parDr) {
            int razaX = getRazaParantezaX(drMas.height);
            deseneazaParanteza(curX + razaX, yDr, nod->dreapta, true);
            curX += razaX * 2 + 5;
        }

        boundingBox dr = deseneazaNod(nod->dreapta, curX, yDr);
        curX += dr.width;

        if (parDr)
        {
            int razaX = getRazaParantezaX(drMas.height);
            deseneazaParanteza(curX + razaX, yDr, nod->dreapta, false);
            curX += razaX * 2 + 5;
        }

        box.width = curX - x;
        int bottomSt = ySt + stMas.height;
        int bottomDr = yDr + drMas.height;
        int bottomOp = yOp + opH;
        box.height = max(bottomOp, max(bottomSt, bottomDr)) - y;
    }
    else if (strcmp(nod->val, "abs") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);
        int maxInaltime = max(textheight(nod->val), argument.height);
        int centruY = y + maxInaltime / 2;
        int argumentY = centruY - argument.height / 2;

        deseneazaLinieModul(x + 5, argumentY, argument.height);
        boundingBox argumentDesenat = deseneazaNod(nod->dreapta, x + 8, argumentY);
        deseneazaLinieModul(x + 13 + argumentDesenat.width, argumentY, argument.height);

        box = { x, argumentY, 2 * 13 + argumentDesenat.width, maxInaltime };
    }
    else if (strcmp(nod->val, "rad") == 0)
    {
        boundingBox argument = masoaraNod(nod->dreapta);

        int argumentY = y + 5;
        char ordinRadical[15];
        strcpy(ordinRadical, nod->limitaJos);

        int marimeFont = FONT_NORMAL;
        if (!estePuterePrincipala)
            marimeFont = FONT_MIC;

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(x - textwidth(ordinRadical) / 2 + 5, argumentY + argument.height / 2 - textheight(ordinRadical), ordinRadical);

        settextstyle(DEFAULT_FONT, HORIZ_DIR, marimeFont);

        int inaltimeRadical = argument.height;
        int latimeRadical = argument.width;

        if (marimeFont == FONT_MIC)
        {
            inaltimeRadical = inaltimeRadical * 0.6;
            latimeRadical = latimeRadical * 0.8;
        }

        deseneazaRadical(x + 5, argumentY, inaltimeRadical, latimeRadical + 4);

        boundingBox argDesenat = deseneazaNod(nod->dreapta, x + 15 + 2, argumentY + 5);

        box.x = x - textwidth(ordinRadical);
        box.y = y;
        if (marimeFont == FONT_MIC)
            box.width = textwidth(ordinRadical) + 12 + (argDesenat.width * 0.8) + 10;
        else
            box.width = textwidth(ordinRadical) + 12 + argDesenat.width + 10;
        box.height = argument.height + 5;
    }
    else if (nod->tip == FUNCTIE)
    {
        boundingBox argument = masoaraNod(nod->dreapta);

        int argumentHeight = argument.height;
        int funcHeight = textheight(nod->val);

        int totalBlockHeight = max(funcHeight, argumentHeight);
        int blockCenterY = y + totalBlockHeight / 2;

        int funcY = blockCenterY - funcHeight / 2;
        int argumentY = blockCenterY - argumentHeight / 2;

        outtextxy(x, funcY, nod->val);
        int funcWidth = textwidth(nod->val);

        int razaX = getRazaParantezaX(argument.height);

        deseneazaParanteza(x + funcWidth + razaX, argumentY, nod->dreapta, true);
        boundingBox argumentDesenat = deseneazaNod(nod->dreapta, x + funcWidth + 2 * razaX + 5, argumentY);
        deseneazaParanteza(x + funcWidth + 2 * razaX + 5 + argumentDesenat.width + razaX, argumentY, nod->dreapta, false);

        box.x = x;
        box.y = y;
        box.width = funcWidth + 4 * razaX + 10 + argumentDesenat.width;
        box.height = totalBlockHeight;
    }

    return box;
}

void deseneazaRadical(int x, int y, int height, int latimeArgument)
{
    setlinestyle(SOLID_LINE, 0, 2);

    int bazaY = y + height;
    int mijlocY = y + height / 2;

    line(x, mijlocY, x + 8, bazaY);
    line(x + 8, bazaY, x + 8, y - 5);
    line(x + 8, y - 5, x + 8 + latimeArgument + 5, y - 5);

    setlinestyle(SOLID_LINE, 0, 1);
}

void deseneazaSimbolIntegrala(int x, int y, int height)
{
    setfillstyle(SOLID_FILL, getcolor());
    setlinestyle(SOLID_LINE, 0, 3);

    int w = 20;
    int h = height;
    int midX = x + w / 2;
    int raza = 5;

    if (h <= 60)
    {
        arc(midX + raza, y + h / 4, 340, 180, raza);
        line(midX, y + h / 4, midX, y + 3 * h / 4);
        arc(midX - raza, y + 3 * h / 4, 160, 360, raza);
    }
    else
    {
        int top = y + 4;
        int bottom = y + h - 4;
        int mid = (top + bottom) / 2;

        arc(midX + raza, top + raza, 340, 180, raza);
        line(midX, top + raza, midX, bottom - raza);
        arc(midX - raza, bottom - raza, 160, 360, raza);
    }
    setlinestyle(SOLID_LINE, 0, 1);
}

void deseneazaSigma(int x, int y, int size)
{
    int h = size;
    int w = size / 2;

    setlinestyle(SOLID_LINE, 0, 2);

    line(x, y, x + w, y);
    line(x, y, x + w / 2, y + h / 2);
    line(x + w / 2, y + h / 2, x, y + h);
    line(x, y + h, x + w, y + h);

    setlinestyle(SOLID_LINE, 0, 1);
}

void deseneazaPi(int x, int y, int size)
{
    int h = size;
    int w = size / 2;

    setlinestyle(SOLID_LINE, 0, 2);

    line(x - w / 4, y, x + w + w / 4, y);
    int leftVertX = x + w / 4;
    line(leftVertX, y, leftVertX, y + h);

    int rightVertX = x + 3 * w / 4;
    line(rightVertX, y, rightVertX, y + h);

    setlinestyle(SOLID_LINE, 0, 1);
}

void deseneazaLinieModul(int x, int y, int height)
{
    setlinestyle(SOLID_LINE, 0, 2);
    line(x, y, x, y + height);
    setlinestyle(SOLID_LINE, 0, 1);
}