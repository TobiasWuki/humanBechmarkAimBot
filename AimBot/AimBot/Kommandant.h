#pragma once
#include "Schuetze.h"
#include "Zielfernrohr.h"
#include <Windows.h>

class Kommandant {

private:
	Schuetze meinSchuetze;
	Zielfernrohr meinZielfernrohr;

public:
	Kommandant();
	void starteBot();
	int bildschirmBreite;
	int bildschirmHoehe;


};