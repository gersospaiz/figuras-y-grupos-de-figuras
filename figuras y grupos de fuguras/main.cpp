#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>
#include <limits>
#include <windows.h>

using namespace std;

// ----------------------------------------------------------
// Clase base abstracta Figura
// ----------------------------------------------------------
class Figura {
public:
    virtual ~Figura() = default;

    virtual double calcularArea() const = 0;
    virtual double calcularPerimetro() const = 0;
    virtual string descripcion() const = 0;

    // Método auxiliar para mostrar información
    void mostrar() const {
        cout << left << setw(30) << descripcion()
             << " | Área: " << fixed << setprecision(2) << setw(10) << calcularArea()
             << " | Perímetro: " << fixed << setprecision(2) << calcularPerimetro() << "\n";
    }
};

// ----------------------------------------------------------
// Rectángulo
// ----------------------------------------------------------
class Rectangulo : public Figura {
private:
    double base;
    double altura;

public:
    Rectangulo(double b, double h) : base(b), altura(h) {
        if (base <= 0 || altura <= 0) {
            throw invalid_argument("Las dimensiones del rectángulo deben ser mayores que cero.");
        }
    }

    double calcularArea() const override {
        return base * altura;
    }

    double calcularPerimetro() const override {
        return 2 * (base + altura);
    }

    string descripcion() const override {
        return "Rectángulo [" + to_string(base) + " × " + to_string(altura) + "]";
    }
};

// ----------------------------------------------------------
// Círculo
// ----------------------------------------------------------
class Circulo : public Figura {
private:
    double radio;

public:
    Circulo(double r) : radio(r) {
        if (radio <= 0) {
            throw invalid_argument("El radio del círculo debe ser mayor que cero.");
        }
    }

    double calcularArea() const override {
        return M_PI * radio * radio;
    }

    double calcularPerimetro() const override {
        return 2 * M_PI * radio;
    }

    string descripcion() const override {
        return "Círculo [r = " + to_string(radio) + "]";
    }
};

// ----------------------------------------------------------
// Triángulo (con validación básica de desigualdad triangular)
// ----------------------------------------------------------
class Triangulo : public Figura {
private:
    double a, b, c;

public:
    Triangulo(double l1, double l2, double l3) : a(l1), b(l2), c(l3) {
        if (a <= 0 || b <= 0 || c <= 0) {
            throw invalid_argument("Los lados del triángulo deben ser mayores que cero.");
        }
        if (a + b <= c || b + c <= a || a + c <= b) {
            throw invalid_argument("No se cumple la desigualdad triangular.");
        }
    }

    double calcularArea() const override {
        // Fórmula de Herón
        double s = (a + b + c) / 2;
        return sqrt(s * (s - a) * (s - b) * (s - c));
    }

    double calcularPerimetro() const override {
        return a + b + c;
    }

    string descripcion() const override {
        return "Triángulo [" + to_string(a) + ", " + to_string(b) + ", " + to_string(c) + "]";
    }
};

// ----------------------------------------------------------
// Grupo de figuras (Composite)
// ----------------------------------------------------------
class GrupoFiguras : public Figura {
private:
    vector<Figura*> componentes;
    string nombre;

public:
    GrupoFiguras(string nom = "Grupo") : nombre(nom) {}

    ~GrupoFiguras() {
        for (auto fig : componentes) {
            delete fig;
        }
    }

    void agregar(Figura* figura) {
        if (figura) {
            componentes.push_back(figura);
        }
    }

    double calcularArea() const override {
        double suma = 0.0;
        for (const auto& fig : componentes) {
            suma += fig->calcularArea();
        }
        return suma;
    }

    double calcularPerimetro() const override {
        double suma = 0.0;
        for (const auto& fig : componentes) {
            suma += fig->calcularPerimetro();
        }
        return suma;
    }

    string descripcion() const override {
        return nombre + " (" + to_string(componentes.size()) + " elementos)";
    }

    void mostrarArbol(int nivel = 0) const {
        string indent(nivel * 4, ' ');
        cout << indent << descripcion()
             << " → Área: " << fixed << setprecision(2) << calcularArea()
             << " | Perímetro: " << fixed << setprecision(2) << calcularPerimetro() << "\n";

        for (const auto& fig : componentes) {
            // Si es un grupo, mostramos recursivamente con más indentación
            if (dynamic_cast<GrupoFiguras*>(fig)) {
                static_cast<GrupoFiguras*>(fig)->mostrarArbol(nivel + 1);
            } else {
                cout << indent << "    └─ " << fig->descripcion()
                     << " → Área: " << fixed << setprecision(2) << fig->calcularArea()
                     << " | Perímetro: " << fixed << setprecision(2) << fig->calcularPerimetro() << "\n";
            }
        }
    }
};

// ----------------------------------------------------------
// Funciones auxiliares para crear figuras
// ----------------------------------------------------------
Figura* crearFigura() {
    cout << "\nTipo de figura:\n";
    cout << "1. Rectángulo\n";
    cout << "2. Círculo\n";
    cout << "3. Triángulo\n";
    cout << "→ ";

    int opcion;
    cin >> opcion;

    try {
        if (opcion == 1) {
            double b, h;
            cout << "Base: "; cin >> b;
            cout << "Altura: "; cin >> h;
            return new Rectangulo(b, h);
        }
        else if (opcion == 2) {
            double r;
            cout << "Radio: "; cin >> r;
            return new Circulo(r);
        }
        else if (opcion == 3) {
            double l1, l2, l3;
            cout << "Lado 1: "; cin >> l1;
            cout << "Lado 2: "; cin >> l2;
            cout << "Lado 3: "; cin >> l3;
            return new Triangulo(l1, l2, l3);
        }
        else {
            cout << "Opción inválida. Se creará un rectángulo por defecto.\n";
            return new Rectangulo(10, 5);
        }
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << "\n";
        return nullptr;
    }
}

// ----------------------------------------------------------
// Menú principal
// ----------------------------------------------------------
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    cout << fixed << setprecision(2);

    GrupoFiguras* raiz = new GrupoFiguras("Escena principal");

    int opcion;
    do {
        cout << "\n=======================================\n";
        cout << "       GESTOR DE FIGURAS GEOMÉTRICAS\n";
        cout << "=======================================\n";
        cout << "1. Crear figura y agregarla a grupo actual\n";
        cout << "2. Crear nuevo subgrupo y entrar en él\n";
        cout << "3. Volver al grupo anterior\n";
        cout << "4. Mostrar estructura completa (árbol)\n";
        cout << "5. Mostrar solo totales del grupo actual\n";
        cout << "0. Salir y liberar memoria\n";
        cout << "→ ";
        cin >> opcion;

        static vector<GrupoFiguras*> pila;
        GrupoFiguras* actual = raiz;

        if (!pila.empty()) {
            actual = pila.back();
        }

        if (opcion == 1) {
            Figura* fig = crearFigura();
            if (fig) {
                actual->agregar(fig);
                cout << "Figura agregada.\n";
            }
        }
        else if (opcion == 2) {
            string nombre;
            cout << "Nombre del nuevo grupo: ";
            cin.ignore();
            getline(cin, nombre);
            if (nombre.empty()) nombre = "Subgrupo";

            GrupoFiguras* nuevo = new GrupoFiguras(nombre);
            actual->agregar(nuevo);
            pila.push_back(nuevo);
            cout << "Entrando en: " << nombre << "\n";
        }
        else if (opcion == 3) {
            if (!pila.empty()) {
                pila.pop_back();
                cout << "Volviendo al grupo anterior.\n";
            } else {
                cout << "Ya estás en el grupo raíz.\n";
            }
        }
        else if (opcion == 4) {
            cout << "\nEstructura completa:\n";
            raiz->mostrarArbol();
        }
        else if (opcion == 5) {
            cout << "\nGrupo actual: " << actual->descripcion() << "\n";
            actual->mostrar();
        }

    } while (opcion != 0);

    cout << "\nLiberando memoria...\n";
    delete raiz;  // Esto libera recursivamente todo gracias al destructor

    cout << "Programa finalizado.\n";
    return 0;
}