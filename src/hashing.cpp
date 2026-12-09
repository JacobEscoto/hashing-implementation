#include <iomanip>
#include <ios>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

// función para obtener el valor final antes de aplicar módulo M.
int calcularValorAntesDeMod(const std::string &llave) {
  std::string fill = llave;

  while (fill.length() < 12) {
    fill += " ";
  }

  int suma = 0;

  for (size_t i = 0; i < 12; i += 2) {
    int code1 = (int)fill[i];
    int code2 = (int)fill[i + 1];

    int par = code1 * 100 + code2;

    suma += par;
    suma = suma % 19937;
  }
  return suma;
}

int hashFold(const std::string &llave, int M) {
  return calcularValorAntesDeMod(llave) % M;
}

void runHashing(const std::vector<std::string> &listaLlaves, int M) {
  std::cout << "\n==> EJECUTANDO CON M = " << M << "\n" << std::endl;
  std::vector<std::string> tabla(M, "");

  int llavesGuardadas = 0;
  int llavesNoGuardadas = 0;

  std::string preModLbl = "Valor antes de mod " + std::to_string(M);
  std::cout << std::left << std::setw(15) << "Llave" << std::setw(25)
            << preModLbl << "Direccion" << std::endl;
  std::cout << std::string(85, '-') << std::endl;

  for (const std::string &llave : listaLlaves) {
    int valorPreMod = calcularValorAntesDeMod(llave);
    int direccion = hashFold(llave, M);

    std::cout << std::left << std::setw(15) << llave << std::setw(25)
              << valorPreMod << std::setw(5) << direccion << " [";

    if (tabla[direccion].empty()) {
      tabla[direccion] = llave;
      std::cout << "Guardada]" << std::endl;
      llavesGuardadas++;
    } else {
      std::cout << "Direccion " << direccion << " ocupada por "
                << tabla[direccion] << "]" << std::endl;
      llavesNoGuardadas++;
    }
  }

  std::cout << std::endl << "==> TABLA FINAL" << std::endl;
  std::cout << std::string(30, '-') << std::endl;

  for (int i = 0; i < M; i++) {
    if (!tabla[i].empty()) {
      std::cout << "Direccion " << std::setw(1) << i << ": " << tabla[i]
                << std::endl;
    }
  }

  double densidad = ((double)llavesGuardadas / M) * 100.0;

  std::cout << std::endl << "==> METRICAS" << std::endl;
  std::cout << std::string(40, '-') << std::endl;
  std::cout << "  - " << llavesGuardadas << " llaves guardadas" << std::endl;
  std::cout << "  - " << llavesNoGuardadas << " llaves que no se guardaron"
            << std::endl;
  std::cout << "  - Densidad del empaquetamiento: " << std::fixed
            << std::setprecision(2) << densidad << "%" << std::endl;
}

int main() {
  std::cout << "==> VERIFICACIÓN" << std::endl;
  std::cout << std::string(65, '-') << std::endl;

  std::string llavePrueba = "LOWELL";
  int preModPrueba = calcularValorAntesDeMod(llavePrueba);
  int direccionPrueba = hashFold(llavePrueba, 101);

  std::cout << std::left << std::setw(10) << llavePrueba
            << " | Valor antes de mod 101: " << std::setw(6) << preModPrueba
            << " | Direccion final: " << direccionPrueba << "\n\n";

  std::vector<std::string> listaLlaves = {
      "MARTINEZ", "HERNANDEZ", "LOPEZ",   "GARCIA",   "RODRIGUEZ", "ZELAYA",
      "FLORES",   "REYES",     "CASTRO",  "MEJIA",    "RIVERA",    "AGUILAR",
      "BONILLA",  "OLIVA",     "PAZ",     "ORELLANA", "MONCADA",   "FIGUEROA",
      "ZUNIGA",   "ALVARADO",  "SUAZO",   "PINEDA",   "MOLINA",    "BANEGAS",
      "ESPINAL",  "CRUZ",      "VASQUEZ", "ORDONEZ",  "RAMIREZ",   "SIERRA"};

  runHashing(listaLlaves, 101);
  runHashing(listaLlaves, 100);

  return 0;
}
