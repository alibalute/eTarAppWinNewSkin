#include "virtual.h"

bool btnSharp = false;
bool btnFlat = false;
bool btnSoree = false;
bool btnKoron = false;;

void Virtual::virSharpPressed(){
	cout << "Pressed\n";
	btnSharp = true;
	btnFlat = false;
	btnSoree = false;
	btnKoron = false;
}

void Virtual::virSharpRelease(){
	cout << "Released\n";
	btnSharp = false;
}