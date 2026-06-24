#pragma once
#include "Schuetze.h"
#include <windows.h>


class Zielfernrohr {

private:

	int feldX = 0; //koordinate vom feld beginn, wird in sucheZiel lokal umgespeichert
	int feldY = 0; //koordinate vom feld beginn
	int indexStart = 0; //array index vom feld beginn
	int indexStop = 0; //der array index wos feld aufhört
	int feldHoehe = 0; //koord größe y vom feld, wird lokal dupliziert
	unsigned char* feldPixel;
	unsigned char* pixelDaten;

	Schuetze meinSchuetze;
	HDC hScreenDC;
	HDC hMemoryDC;
	HBITMAP hBitmap;

public:
		
	Zielfernrohr();
	void vermesseSpielfeld(int bildschirmBreite, int bildschirmHoehe);
	void sucheZiel(int bildschirmBreite, int bildschirmHoehe);
	

};