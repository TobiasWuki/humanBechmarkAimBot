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


		// Hier drinnen setzen wir ALLES auf 0, was im Header steht.
		// Danach hält Visual Studio bei C26495 für immer die Klappe!

	


	/*std::cout << "sleepy" << std::endl;
	Sleep(5000);*/
	

	// 1. Verbindung zum Bildschirm herstellen
	hScreenDC = GetDC(NULL);
	hMemoryDC = CreateCompatibleDC(hScreenDC);

	// 2. Deine Variablen für den Kasten
	int kastenX = 0;
	int kastenY = 0;
	int breite = bildschirmBreite;
	int hoehe = bildschirmHoehe;

	// 3. Die digitale Fotoplatte im RAM erstellen und einlegen
	hBitmap = CreateCompatibleBitmap(hScreenDC, breite, hoehe);
	SelectObject(hMemoryDC, hBitmap);

	// 4. Der eigentliche Kopierbefehl (Das "Blitzen")
	BitBlt(hMemoryDC, 0, 0, breite, hoehe, hScreenDC, kastenX, kastenY, SRCCOPY);

	// 1. Windows mitteilen, wie das Pixel-Format aussehen soll
	BITMAPINFOHEADER infoHeader = { 0 };
	infoHeader.biSize = sizeof(BITMAPINFOHEADER);
	infoHeader.biWidth = breite;
	infoHeader.biHeight = -hoehe; // Minuszeichen sorgt dafür, dass das Bild von oben nach unten gespeichert wird
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 32;    // 32 Bit = 4 Bytes pro Pixel (Blau, Grün, Rot, Alpha)
	infoHeader.biCompression = BI_RGB;

	// 2. Das C++ Array (den Speicher) für die Pixel anlegen
	// Ein Pixel hat 4 Bytes, also ist die Gesamtgröße: Breite * Höhe * 4
	int gesamtBytes = breite * hoehe * 4;
	pixelDaten = new unsigned char[gesamtBytes];

	// 3. Die Fotoplatte in unser C++ Array auslesen
	GetDIBits(hMemoryDC, hBitmap, 0, hoehe, pixelDaten, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);


	
	// Wir berechnen den exakten Index für die Mitte deines Monitors (z.B. X=960, Y=540)
	//int testIndex = ((bildschirmHoehe / 2) * bildschirmBreite + (bildschirmBreite / 2)) * 4;

	//// Wir geben die nackten Zahlen aus, die Windows an diesem Punkt im RAM ablegt
	//std::cout << "Live-Farbe in der Bildschirm-Mitte -> "
	//	<< "B: " << (int)pixelDaten[testIndex] << " | "
	//	<< "G: " << (int)pixelDaten[testIndex + 1] << " | "
	//	<< "R: " << (int)pixelDaten[testIndex + 2] << std::endl;

	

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

		// 1. Das C++ Array (RAM) komplett freigeben
		if (pixelDaten) {
			delete[] pixelDaten;
			pixelDaten = nullptr; // Verhindert Abstürze durch "Dangling Pointers"
		}

		// 2. Die Fotoplatte (Bitmap) aus dem Grafikspeicher löschen
		if (hBitmap) {
			DeleteObject(hBitmap);
		}

		// 3. Den virtuellen Speicher-Gerätekontext (Klon) löschen
		if (hMemoryDC) {
			DeleteDC(hMemoryDC);
		}

		// 4. Die Verbindung zum echten Bildschirm trennen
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

		// 1. Verbindung zum Bildschirm herstellen
		hScreenDC = GetDC(NULL);
		hMemoryDC = CreateCompatibleDC(hScreenDC);

		// 2. Deine Variablen für den Kasten
		int kastenX = lokalFeldX;
		int kastenY = lokalFeldY;
		int breite = lokalBildschirmBreite;
		int hoehe = lokalFeldHoehe;

		// 3. Die digitale Fotoplatte im RAM erstellen und einlegen
		hBitmap = CreateCompatibleBitmap(hScreenDC, breite, hoehe);
		SelectObject(hMemoryDC, hBitmap);

		// 4. Der eigentliche Kopierbefehl (Das "Blitzen")
		BitBlt(hMemoryDC, 0, 0, breite, hoehe, hScreenDC, kastenX, kastenY, SRCCOPY);

		GdiFlush();

		// 1. Windows mitteilen, wie das Pixel-Format aussehen soll
		BITMAPINFOHEADER infoHeader = { 0 };
		infoHeader.biSize = sizeof(BITMAPINFOHEADER);
		infoHeader.biWidth = breite;
		infoHeader.biHeight = -hoehe; // Minuszeichen sorgt dafür, dass das Bild von oben nach unten gespeichert wird
		infoHeader.biPlanes = 1;
		infoHeader.biBitCount = 32;    // 32 Bit = 4 Bytes pro Pixel (Blau, Grün, Rot, Alpha)
		infoHeader.biCompression = BI_RGB;

		// 2. Das C++ Array (den Speicher) für die Pixel anlegen
		// Ein Pixel hat 4 Bytes, also ist die Gesamtgröße: Breite * Höhe * 4

		feldPixel = new unsigned char[gesamtBytes];

		// 3. Die Fotoplatte in unser C++ Array auslesen
		GetDIBits(hMemoryDC, hBitmap, 0, hoehe, feldPixel, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);


		koordX = 0;
		koordY = 0;


		
			if (indexKasten >= 4) {

				for (int j = 0; j < indexKasten - 4; j += 4) {

					//if ((feldPixel[j] == 251) && (feldPixel[j + 1] == 245) && (feldPixel[j + 2] == 237)) {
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

		// 1. Das C++ Array (RAM) komplett freigeben
		if (feldPixel) {
			delete[] pixelDaten;
			pixelDaten = nullptr; // Verhindert Abstürze durch "Dangling Pointers"
		}
		// 2. Die Fotoplatte (Bitmap) aus dem Grafikspeicher löschen
		if (hBitmap) {
			DeleteObject(hBitmap);
		}
		// 3. Den virtuellen Speicher-Gerätekontext (Klon) löschen
		if (hMemoryDC) {
			DeleteDC(hMemoryDC);
		}
		// 4. Die Verbindung zum echten Bildschirm trennen
		if (hScreenDC) {
			ReleaseDC(NULL, hScreenDC);
		}

		/* 2. ZEIT-MESSUNG STOPPEN (Sofort nach der Suche, BEVOR das Sleep kommt!)
		auto endZeit = std::chrono::high_resolution_clock::now();

		 3. DIFFERENZ IN MIKROSEKUNDEN BERECHNEN (1 Millisekunde = 1000 Mikrosekunden)
		auto dauer = std::chrono::duration_cast<std::chrono::microseconds>(endZeit - startZeit).count();


		 In die Konsole drucken (z.B. "Interne Rechenzeit: 450 Mikrosekunden")
		std::cout << "Interne Rechenzeit: " << dauer << " Mikrosekunden" << std::endl;*/

		Sleep(20);
	}
};