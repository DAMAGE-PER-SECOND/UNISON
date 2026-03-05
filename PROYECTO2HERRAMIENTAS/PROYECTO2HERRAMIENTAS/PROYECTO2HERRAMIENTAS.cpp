// PROYECTO #2: Resistencia de hoja por técnica de 4 puntas colineal
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
using namespace std;

int main() {
/////////// DECLARACION DE VARIABLES ////////////////////////////////////////////////
	const double X = 4.53236; // Pi/ln(2)
	double V2, V3, I, V, R;
	int count = 0;
	bool veritas;
/////////// USO DE ACTIVIDAD2.TXT ////////////////////////////////////////////////
	ifstream data("Actividad2.txt");
	if (!data.is_open()) {
		cout << "ERROR: No se pudo abrir el archivo de leida." << endl;
		return 0;
	}
	else { cout << "El programa de leida ha sido abierto exitosamente."; }

	ofstream tout("OUTPUTPROYECTO2.txt");
	if (!tout.is_open()) {
		cout << "ERROR: No se pudo abrir el archivo de resultados." << endl;
		return 0;
	}
	else {
		cout << "El programa de resultados ha sido abierto exitosamente." << endl
			<< endl << "Los resultados deberian haber sido escritos en OUTPUTPROYECTO2.txt";
	}
	/////////// PRESENTACION ////////////////////////////////////////////////////////////
	tout << "________________________________________________________" << endl <<
		"PROYECTO #2 : RESISTENCIA DE HOJA POR TECNICA DE 4 PUNTAS COLINEAL" << endl <<
		"Integrantes del equipo:" << endl <<
		"Julio Andres Torres Cota" << endl <<
		"Angel Alejandro Saucedo Garcia" << endl <<
		"Israel Reyes Otero" << endl <<
		"Rafael Fernando Carpizo Corrales" << endl <<
		"________________________________________________________" << endl;
	//////////////////////////////////////////////////////////////////////////////////////

	string line;
	getline(data, line); //	Saltar encabezado de linea

	////// LECTURA DE ATOS , ASISTIDO CON IA ///////////////////
	while (getline(data, line)) {
		// Step 1: Replace commas with dots
		for (char& c : line) {
			if (c == ',') c = '.';
		}

		// Step 2: Parse values from the cleaned line
		stringstream ss(line);
		if (!(ss >> V3 >> I >> V >> V2)) {
			tout << "Error al parsear la línea: " << line << endl;
			continue; // skip this line if parsing fails
		}
		////// CALCULAR RESISTENCIA DE HOJA /////////////////////
		R = X * (abs(V3 - V2)) / I;
		/////////////////////////////////////////////////////////
		// Step 3: Check veritas condition
		veritas = (abs(V3 - V2) >= 0.009 && abs(V3 - V2) <= 0.011);

		if (!veritas) {
			tout << "--- Lectura #" << count << " --------------------" << endl <<
				"Saltando linea #" << count << " (VDIFF fuera de rango)" << endl <<
				"VDIFF = " << abs((V3 - V2)) << " V" << endl;
			count++;
			continue;
		}

		// Step 4: Print values only if veritas is true
		tout << "--- Lectura #" << count << " --------------------" << endl
			<< "Voltaje de entrada = " << V << " V" << endl
			<< "Corriente de entrada = " << I << " A" << endl
			<< "Voltaje de rama 2 = " << V2 << " V" << endl
			<< "Voltaje en rama 3 = " << V3 << " V" << endl
			<< "VDIFF = " << abs((V3 - V2)) << " V" << endl
			<< "Resistencia de hoja : " << R << "Ohms" << endl;

		count++;
	}
	//////// FINALIZAR PROGRAMA ///////////////////////////
	data.close();
	return 0;
}