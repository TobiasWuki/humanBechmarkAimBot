#include "Schuetze.h"
#include <Windows.h>
#include <iostream>
#include "Zielfernrohr.h"
#include "Kommandant.h"

Schuetze::Schuetze() {
}




void Schuetze::Schuss(double zielX, double zielY, int bildschirmBreite, int bildschirmHoehe) {


	double windowsX = zielX * (65535.0 / bildschirmBreite);
	double windowsY = zielY * (65535.0 / bildschirmHoehe);

	INPUT formular = { 0 };
	formular.type = INPUT_MOUSE;
	formular.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
	formular.mi.dx = (LONG)windowsX;
	formular.mi.dy = (LONG)windowsY;
	SendInput(1, &formular, sizeof(INPUT));

	INPUT down = { 0 };
	down.type = INPUT_MOUSE;
	down.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	
	SendInput(1, &down, sizeof(INPUT));



	INPUT up = { 0 };
	up.type = INPUT_MOUSE;
	up.mi.dwFlags = MOUSEEVENTF_LEFTUP;
	
	SendInput(1, &up, sizeof(INPUT));


}

	 
