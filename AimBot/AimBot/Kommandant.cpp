#include <Windows.h>
#include "Kommandant.h"
#include <iostream>
#include "Schuetze.h"
#include "Zielfernrohr.h"

Kommandant::Kommandant() {

	SetProcessDPIAware();
	bildschirmBreite = GetSystemMetrics(SM_CXSCREEN);
	bildschirmHoehe = GetSystemMetrics(SM_CYSCREEN);



	std::cout << "Enter = Aimbot STARTEN, Esc = Aimbot BEENDEN" << std::endl;

    bool starteSpiel = true;

    while (true) {

        if (GetAsyncKeyState(VK_RETURN) & 0x8000) {

            // 1. Tasten-Entprellung
            while (GetAsyncKeyState(VK_RETURN) & 0x8000) { Sleep(5); }

            // 3. Match starten (Einmessen und die 32 Runden abfeuern)
            meinZielfernrohr.vermesseSpielfeld(bildschirmBreite, bildschirmHoehe);
            meinZielfernrohr.sucheZiel(bildschirmBreite, bildschirmHoehe);


        }

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            while (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { Sleep(5); }
            break;
        }
        Sleep(10);
    }
}




