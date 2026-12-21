#include "vizualizator.h"

int main()
{
    initwindow(1200, 600, "Vizualizator Formule Matematice", 200, 100);

    culori[0].culoarePrincipala = MY_DARK_PURPLE;
    culori[0].culoareSecundara = MY_LIGHT_PURPLE;
    culori[0].culoareAuxiliara = WHITE;

    culori[1].culoarePrincipala = MY_LIGHT_PURPLE;
    culori[1].culoareSecundara = MY_DARK_PURPLE;
    culori[1].culoareAuxiliara = BLACK;

    Creare_Pagina_Start();
    getch();
    closegraph();
    return 0;
}