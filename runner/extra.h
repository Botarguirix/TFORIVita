// Lo que anade el port: menu de opciones (SELECT + START) y contador de FPS.
#pragma once
#include "../comun/plat.h"
namespace extra {
void iniciar(bool prueba);             // tras abrir los datos; en pruebas no se guarda nada
bool paso(plat::Mando& m,double ms);   // true = menu abierto: el juego no avanza
void dibuja();                         // encima de todo: menu y FPS
bool logro(const std::string& id); void gana(const std::string& id);
bool mitad();                          // opcion: dibujar uno de cada dos cuadros cuando no llega a 60
}
