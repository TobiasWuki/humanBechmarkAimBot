#include "Zielfernrohr.h"
#include "Kommandant.h"
#include <Windows.h>
#include <iostream>
#include "Schuetze.h"
#include <chrono>


#pragma warning(suppress : 6387)


Zielfernrohr::Zielfernrohr() {

}
void Zielfernrohr::vermesseSpielfeld(int bildschirmBreite, int bildschirmHoehe) {

	hScreenDC = GetDC(NULL);
	hMemoryDC = CreateCompatibleDC(hScreenDC);

	int kastenX = 0;
	int kastenY = 0;
	int breite = bildschirmBreite;
	int hoehe = bildschirmHoehe;

	hBitmap = CreateCompatibleBitmap(hScreenDC, breite, hoehe);
	SelectObject(hMemoryDC, hBitmap);

	BitBlt(hMemoryDC, 0, 0, breite, hoehe, hScreenDC, kastenX, kastenY, SRCCOPY);

	BITMAPINFOHEADER infoHeader = { 0 };
	infoHeader.biSize = sizeof(BITMAPINFOHEADER);
	infoHeader.biWidth = breite;
	infoHeader.biHeight = -hoehe; // Minuszeichen sorgt dafür, dass das Bild von oben nach unten gespeichert wird
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 32;    // 32 Bit = 4 Bytes pro Pixel (Blau, Grün, Rot, Alpha)
	infoHeader.biCompression = BI_RGB;


	int gesamtBytes = breite * hoehe * 4;
	pixelDaten = new unsigned char[gesamtBytes];


	GetDIBits(hMemoryDC, hBitmap, 0, hoehe, pixelDaten, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);
	

	for (int i = 0; i < gesamtBytes; i += 4) {
	
		indexStart++;

		if ((pixelDaten[i] == 209) && (pixelDaten[i + 1] == 135) && (pixelDaten[i + 2] == 43)) {


			int zaehler = 0;

			for (int y = i; y < gesamtBytes; y += 4) {

				feldHoehe++;

				if ((pixelDaten[y] == 244) && (pixelDaten[y + 1] == 232) && (pixelDaten[y + 2] == 230)) {

					zaehler++;

					if (zaehler == bildschirmBreite / 2) {

						break;
					}
				}
				else {
					zaehler = 0;
				}
			}
			break;
		}

	}




	indexStop = (indexStart + feldHoehe) * 4;
	indexStart = indexStart * 4;

	feldHoehe = (feldHoehe--) / bildschirmBreite;
	feldY = (indexStart / 4) / bildschirmBreite;
 
	indexStop = 0;
	indexStart = 0;


		if (pixelDaten) {
			delete[] pixelDaten;
			pixelDaten = nullptr; // Verhindert Abstürze durch "Dangling Pointers"
		}

		if (hBitmap) {
			DeleteObject(hBitmap);
		}

		if (hMemoryDC) {
			DeleteDC(hMemoryDC);
		}

		if (hScreenDC) {
			ReleaseDC(NULL, hScreenDC);
		}
	
};





#pragma warning(suppress : 6385)


void Zielfernrohr::sucheZiel(int bildschirmBreite, int bildschirmHoehe) {

	bool gestartet = true;

	int lokalFeldX = feldX; //lokal für schneller, feldX ist koordinate des feld starts
	int lokalFeldY = feldY - 20; //lokal für schneller, feldY ist koordinate des feld starts

	int zielX = 0; //das ziel im endeffekt - Bildschirmkoordinaten
	int zielY = 0;

	int koordX = 0; //Kastenkoordinaten
	int koordY = 0;

	int lokalBildschirmBreite = bildschirmBreite;
	int lokalBildschirmHoehe = bildschirmHoehe;

	int lokalFeldHoehe = feldHoehe; //koord größe y vom feld

	int indexKasten = lokalFeldHoehe * 4 * lokalBildschirmBreite; //index Höhe vom Kasten
	int gesamtBytes = lokalBildschirmBreite * lokalFeldHoehe * 4;






	for (int i = 0; i < 36; i++) {

		//auto startZeit = std::chrono::high_resolution_clock::now();


		hScreenDC = GetDC(NULL);
		hMemoryDC = CreateCompatibleDC(hScreenDC);

		int kastenX = lokalFeldX;
		int kastenY = lokalFeldY;
		int breite = lokalBildschirmBreite;
		int hoehe = lokalFeldHoehe;


		hBitmap = CreateCompatibleBitmap(hScreenDC, breite, hoehe);
		SelectObject(hMemoryDC, hBitmap);

		BitBlt(hMemoryDC, 0, 0, breite, hoehe, hScreenDC, kastenX, kastenY, SRCCOPY);

		GdiFlush();


		BITMAPINFOHEADER infoHeader = { 0 };
		infoHeader.biSize = sizeof(BITMAPINFOHEADER);
		infoHeader.biWidth = breite;
		infoHeader.biHeight = -hoehe; 
		infoHeader.biPlanes = 1;
		infoHeader.biBitCount = 32;   
		infoHeader.biCompression = BI_RGB;

		feldPixel = new unsigned char[gesamtBytes];


		GetDIBits(hMemoryDC, hBitmap, 0, hoehe, feldPixel, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);


		koordX = 0;
		koordY = 0;


		
			if (indexKasten >= 4) {

				for (int j = 0; j < indexKasten - 4; j += 4) {

					if ((feldPixel[j] == 252) && (feldPixel[j + 1] == 246) && (feldPixel[j + 2] == 239)) {

						break;

					}

					koordX++;

					if (koordX == lokalBildschirmBreite) {

						koordY++;
						koordX = 0;

					}


				}
			}
		



		zielY = koordY + feldY;
		zielX = koordX;



		meinSchuetze.Schuss(zielX, zielY, bildschirmBreite, bildschirmHoehe);

		if (feldPixel) {
			delete[] pixelDaten;
			pixelDaten = nullptr; 
		}
		
		if (hBitmap) {
			DeleteObject(hBitmap);
		}
		
		if (hMemoryDC) {
			DeleteDC(hMemoryDC);
		}

		if (hScreenDC) {
			ReleaseDC(NULL, hScreenDC);
		}

		/*
		auto endZeit = std::chrono::high_resolution_clock::now();
		auto dauer = std::chrono::duration_cast<std::chrono::microseconds>(endZeit - startZeit).count();
		std::cout << "Interne Rechenzeit: " << dauer << " Mikrosekunden" << std::endl;*/

		Sleep(20);
	}
};
