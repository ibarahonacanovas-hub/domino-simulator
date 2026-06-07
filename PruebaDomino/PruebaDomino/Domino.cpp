#include <iostream>
#include <ctime>
#include <string>
#include <cstdlib>
#include<stdlib.h>
#include<fstream>
#include<iomanip>
// Declaramos bibliotecas neecesarias para el correcto funcionamiento del programa

using namespace std; /* Nos permite emplear las palabras reservadas cout y cin,
					estando estas guardadas en el espacio de nombres estandar (namespace std)*/

short int aleat() // Funcion que nos ayuda a poseer numeros aleatorios
{
	short int numAleatorio;
	int minimo = 0, maximo = 6;
	numAleatorio = minimo + rand() % (maximo + 1 - minimo);
	return numAleatorio;
}
string toStr(int n) // Funcion que nos transforma los numeros gnerados anteriormente de forma int a la forma string, es decir en forma de cadena de numeros
{
	string str = "";
	str = std::to_string(n);
	return (str);
}
string fichaToStr(short int izquierda, short int derecha) // Nos devuelve una cadena que forma la ficha que sera empleada en nuestro domino, compuesta por dos numeros strings, generados de forma aleatoria 
{
	return ("|" + toStr(izquierda) + "-" + toStr(derecha) + "|");
}

bool puedePonerIzq(string tablero, short int fichaN1, short int fichaN2)/*Comprobamos si el numero derecho de la ficha es igual
																		 al numero de la parte izquierda de la ficha del tablero*/
{
	bool puede = false;
	if (tablero[1] == to_string(fichaN2)[0])
	{
		puede = true;
	}
	return puede;
}
string ponerFichaIzq(string tablero, short int fichaN1, short int fichaN2) /* Añadimos la ficha que emplea el jugador al tablero de juego
																		   de forma que la ficha jugada se posicione al lado izquierdo
																		   del tablero */
{
	return fichaToStr(fichaN1, fichaN2) + tablero;
}

bool puedePonerIzqReves(string tablero, short int fichaN1, short int fichaN2) /* Comprobamos si se puede colocar la ficha del otro lado (de forma que se añada dada
																			   la vuelta por asi decirlo), es decir miramos el numero de la izquierda
																			   de la ficha para que sea igual al izquierdo de la ficha del  tablero */
{
	bool puede = false;
	if (tablero[1] == to_string(fichaN1)[0])
	{
		puede = true;
	}
	return puede;
}
string ponerFichaIzqReves(string tablero, short int fichaN1, short int fichaN2) /* Colocamos la ficha dada la vuelta respecto a como se muestra en ponerfichaIzq */
{
	return fichaToStr(fichaN2, fichaN1) + tablero;
}

bool puedePonerDer(string tablero, short int fichaN1, short int fichaN2)/*Comprobamos si el numero de la izquierda de la  ficha es igual
																		 al numero de la parte derecha de la ficha del tablero*/
{
	bool puede = false;
	if (tablero[tablero.length() - 2] == to_string(fichaN1)[0])
	{
		puede = true;
	}
	return puede;
}
string ponerFichaDer(string tablero, short int fichaN1, short int fichaN2)/* Añadimos la ficha que emplea el jugador al tablero de juego de
																		  forma que la ficha jugada se posicione al lado derecho
																		  de nuestra ficha del tablero*/
{
	return tablero + fichaToStr(fichaN1, fichaN2);
}

bool puedePonerDerReves(string tablero, short int fichaN1, short int fichaN2)// Comparamos el numero de la derecha de la ficha con el derecho del tablero
{
	bool puede = false;
	if (tablero[tablero.length() - 2] == to_string(fichaN2)[0])
	{
		puede = true;
	}
	return puede;
}
string PonerFichaDerReves(string tablero, short int fichaN1, short int fichaN2)/* Colocamos la ficha del jugador de forma inversa a la opcion
																				de ponerfichaDer, se coloca a la derecha del tablero*/
{
	return tablero + fichaToStr(fichaN2, fichaN1);
}

void mostrarTablero(short int fichaN1, short int fichaN2, string tablero, int numColocadas, int numRobadas) /*Funcion en la que realizamos el menu del juego
																											de tipo void con lo cual no posee return */
{
	cout << "----------------------------" << endl;
	cout << "|          TABLERO         |" << endl;
	cout << "----------------------------" << endl;
	cout << "                            " << endl;
	cout << "      " << tablero << endl; // Mostramos la ficha de inicio de partida con la cual empezamos a jugar y a comparar para colocar
	cout << "                            " << endl;
	cout << "Has colocado " << numColocadas << " fichas." << endl; // Cantidad de fichas colocadas al acabar un turno
	cout << "                            " << endl;
	cout << "Has robado " << numRobadas << " fichas." << endl; //Cantidad de fichas colocadas al acabar un turno
	cout << "                            " << endl;
	cout << "Tu ficha actual : " << "|" << fichaN1 << "-" << fichaN2 << "|" << endl; // Se muestra  en pantalla la ficha que debe usar el jugador en su turno
	cout << "                            " << endl;
}
int mostrarMenu() //mostramos el menu de juego con sus opciones y guardamos la opcion elegidda para luego volver a demandar otra o la misma
{
	int opcionElegida;
	cout << " --------------------------" << endl;
	cout << " |    MENU DE OPCIONES    |" << endl;
	cout << " --------------------------" << endl;
	cout << "                            " << endl;
	cout << " 1.- Poner ficha por la izquierda." << endl;
	cout << "                            " << endl;
	cout << " 2.- Poner ficha por la derecha." << endl;
	cout << "                            " << endl;
	cout << " 3.- Robar una nueva ficha." << endl;
	cout << "                            " << endl;
	cout << " 4.- Guardar la partida actual." << endl;
	cout << "                            " << endl;
	cout << " 5.- Cargar la partida guardada previamente." << endl;
	cout << "                            " << endl;
	cout << " 0.- Salir del juego." << endl;
	cout << "                            " << endl;
	cout << " Por favor, elija un movimiento:" << endl;
	cout << "                            " << endl;
	cin >> opcionElegida; // Se guarda la opcion escrita por el jugador 
	return (opcionElegida);
}

int main() // Funcion principal del programa 
{
	short int fichaN1 = aleat(); // fichaN1 cada vez que se emplea te conducira a generar un numero random
	short int fichaN2 = aleat(); // fichaN2 cada vez que se emplea te conducira a generar un numero random
	bool puede; // Para que las opciones de colocar sean posibles o no
	srand(time(NULL)); /* Logramos generar numeros totalmente aleatorios,
					  gracias a que se genera uno distinto dependiendo del momento temporal en el que compiles el programa*/
	string tablero = fichaToStr(aleat(), aleat()); // Ficha inicial del juego con numeros random
	int numColocadas = 0, numRobadas = 0;  // Variables de cantidad que marcan el inicio del contador de colocadas y robadas
	int opcionElegida;
	while (numColocadas < 28) // Condicinal el cual dice q mientras el numero de fichas colocadas sea menor a x  podras seguir jugando 
	{
		system("cls"); // Limpia la pantalla
		short int fichaN1 = aleat();
		short int fichaN2 = aleat();
		mostrarTablero(fichaN1, fichaN2, tablero, numColocadas, numRobadas);
		opcionElegida = mostrarMenu();
		while ((opcionElegida < 0) || (opcionElegida > 5)) /*Metemos la opcion, si la opcion seleccionada por el jugador
													   no es valida nos saltara el aviso de opcion incorrecta*/
		{
			system("cls"); // Limpia la pantalla 
			cout << "                            " << endl;
			cout << " La opcion que has elegido no es valida." << endl;
			cout << "                            " << endl;
			mostrarTablero(fichaN1, fichaN2, tablero, numColocadas, numRobadas);
			opcionElegida = mostrarMenu();
		}
		switch (opcionElegida) // Depende de la opcion elegida dentro de los parametros poseemos distintas opciones de jugada
		{
			{
		case 1: // Primer caso del menu el cual nos dice de colocar a la izquierda la ficha

			if (puedePonerIzq(tablero, fichaN1, fichaN2)) // Se hace la comprobacion de la posible colocacion con el bool y se coloca con la funcion string
			{
				tablero = ponerFichaIzq(tablero, fichaN1, fichaN2);
				numColocadas++; // Se aumenta el contador de ficahs colocadas
			}
			else if (puedePonerIzqReves(tablero, fichaN1, fichaN2)) // Se hace la comprobacion de la posible colocacion con el bool y se coloca con la funcion string
			{
				tablero = ponerFichaIzqReves(tablero, fichaN1, fichaN2);
				numColocadas++; // Se aumenta el contador de fichas colocadas
			}
			else // No podemos realizar el movimiento de colocar por el lado izquierdo
			{
				cout << "                            " << endl;
				cout << " no puedes poner la ficha en el lado izquierdo." << endl;
				cout << "                            " << endl;
			}
			break;
			}
		case 2: // Segundo caso del menu  el cual nos dice de colocar una ficha por el lado derecho del tablero 
		{
			{
				if (puedePonerDer(tablero, fichaN1, fichaN2)) // Al comprobar la opcion de colocacion en el bool y al dar true, pasamos al string el cual coloca la ficha 
				{
					tablero = ponerFichaDer(tablero, fichaN1, fichaN2);
					numColocadas++; // Se aumenta el contador de fichas colocadas
				}
				else if (puedePonerDerReves(tablero, fichaN1, fichaN2))/* Al comprobar la opcion de colocacion en el bool y dar true
																	   pasamos al string, el cual coloca la ficha*/
				{
					tablero = PonerFichaDerReves(tablero, fichaN1, fichaN2);
					numColocadas++; // Se aumenta el contador de fichas colocadas
				}
				else // El bool nos da false entonces no se puede colocar la ficha 
				{
					cout << "                            " << endl;
					cout << "no puedes poner la ficha en el lado derecho." << endl;
					cout << "                            " << endl;
				}
				break;
			}
		}
		case 3: // Robamos lo cual nos generara una ficha nueva y esta la sustituimos a la anterior que poseia nuestro jugador
		{
			cout << "                            " << endl;
			cout << "Elegiste robar nueva ficha." << endl;
			cout << "                            " << endl;
			numRobadas++; // Se aumenta el contador de  fichas robadas
			short int fichaN1 = aleat();
			short int fichaN2 = aleat();
			break;
		}
		case 4: // Nos proporciona la oportunidad de guardar el progreso de la partida en un archivo de texto, para poder ser reanudada mas adelante
		{
			ofstream archivo;
			archivo.open("PartidaGuardada.txt");
			archivo << tablero << endl;
			archivo << numColocadas << endl;
			archivo << numRobadas << endl;
			archivo << fichaN1 << fichaN2 << endl;
			archivo.close();
			break;
		}
		case 5: /*Nos proporciona la oportunidad de cargar la partida guardada anteriormente,
			   mediante la leida del archivo de texto en el que habiamos guardado en la anterior opcion*/
		{
			ifstream archivo;
			archivo.open("PartidaGuardada.txt");
			archivo >> tablero;
			archivo >> numColocadas;
			archivo >> numRobadas;
			archivo >> fichaN1 >> fichaN2;
			archivo.close();
			break;
		}
		case 0: // Al elegir la opcion 0 el programa se cerrara acabando con ello la partida en curso
		{
			cout << "                            " << endl;
			cout << "Gracias por jugar,GG." << endl;
			cout << "                            " << endl;
			return 0;
		}

		}
	}
}






