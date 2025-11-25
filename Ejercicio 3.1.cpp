#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Clase base Animal
class Animal {
protected:
    string nombre;
    int edad;
    double peso;

public:
    // Constructor
    Animal(string nombre, int edad, double peso) {
        setNombre(nombre);
        setEdad(edad);
        setPeso(peso);
    }

    // Getters
    string getNombre() const {
        return nombre;
    }

    int getEdad() const {
        return edad;
    }

    double getPeso() const {
        return peso;
    }

    // Setters
    void setNombre(string n) {
        nombre = n;
    }

    void setEdad(int e) {
        if (e >= 0) {
            edad = e;
        } else {
            cout << "Error: La edad no puede ser negativa" << endl;
            edad = 0;
        }
    }

    void setPeso(double p) {
        if (p > 0) {
            peso = p;
        } else {
            cout << "Error: El peso debe ser positivo" << endl;
            peso = 0;
        }
    }

    // Métodos virtuales
    virtual void hacerSonido() const {
        cout << "El animal hace un sonido genérico" << endl;
    }

    virtual void mostrarInfo() const {
        cout << "--- Información del Animal ---" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
    }

    virtual ~Animal() {}
};

// Clase intermedia Mamífero
class Mamifero : public Animal {
protected:
    bool tieneColaMamifero;

public:
    // Constructor
    Mamifero(string nombre, int edad, double peso, bool tieneColaMamifero)
        : Animal(nombre, edad, peso) {
        setTieneColaMamifero(tieneColaMamifero);
    }

    // Getters
    bool getTieneColaMamifero() const {
        return tieneColaMamifero;
    }

    // Setters
    void setTieneColaMamifero(bool cola) {
        tieneColaMamifero = cola;
    }

    // Métodos virtuales sobrescritos
    void hacerSonido() const override {
        cout << "El mamífero hace un sonido típico de mamífero" << endl;
    }

    void mostrarInfo() const override {
        cout << "--- Información del Mamífero ---" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
        cout << "¿Tiene cola?: " << (tieneColaMamifero ? "Sí" : "No") << endl;
    }

    virtual ~Mamifero() {}
};

// Clase intermedia Ave
class Ave : public Animal {
protected:
    double envergaduraAlas;

public:
    // Constructor
    Ave(string nombre, int edad, double peso, double envergaduraAlas)
        : Animal(nombre, edad, peso) {
        setEnvergaduraAlas(envergaduraAlas);
    }

    // Getters
    double getEnvergaduraAlas() const {
        return envergaduraAlas;
    }

    // Setters
    void setEnvergaduraAlas(double envergadura) {
        if (envergadura > 0) {
            envergaduraAlas = envergadura;
        } else {
            cout << "Error: La envergadura debe ser positiva" << endl;
            envergaduraAlas = 0;
        }
    }

    // Métodos virtuales sobrescritos
    void hacerSonido() const override {
        cout << "El ave hace un sonido típico de ave" << endl;
    }

    void mostrarInfo() const override {
        cout << "--- Información del Ave ---" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
        cout << "Envergadura de alas: " << fixed << setprecision(2) << envergaduraAlas << " m" << endl;
    }

    virtual ~Ave() {}
};

// Clase Perro hereda de Mamífero
class Perro : public Mamifero {
public:
    // Constructor
    Perro(string nombre, int edad, double peso, bool tieneColaMamifero)
        : Mamifero(nombre, edad, peso, tieneColaMamifero) {}

    // Métodos sobrescritos
    void hacerSonido() const override {
        cout << "¡Guau guau!" << endl;
    }

    void mostrarInfo() const override {
        cout << "=== PERRO ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
        cout << "¿Tiene cola?: " << (tieneColaMamifero ? "Sí" : "No") << endl;
        cout << "==============\n" << endl;
    }
};

// Clase Gato hereda de Mamífero
class Gato : public Mamifero {
public:
    // Constructor
    Gato(string nombre, int edad, double peso, bool tieneColaMamifero)
        : Mamifero(nombre, edad, peso, tieneColaMamifero) {}

    // Métodos sobrescritos
    void hacerSonido() const override {
        cout << "¡Miau miau!" << endl;
    }

    void mostrarInfo() const override {
        cout << "=== GATO ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
        cout << "¿Tiene cola?: " << (tieneColaMamifero ? "Sí" : "No") << endl;
        cout << "=============\n" << endl;
    }
};

// Clase Loro hereda de Ave
class Loro : public Ave {
public:
    // Constructor
    Loro(string nombre, int edad, double peso, double envergaduraAlas)
        : Ave(nombre, edad, peso, envergaduraAlas) {}

    // Métodos sobrescritos
    void hacerSonido() const override {
        cout << "¡Squawk! ¡Hola! ¡Squawk!" << endl;
    }

    void mostrarInfo() const override {
        cout << "=== LORO ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
        cout << "Envergadura de alas: " << fixed << setprecision(2) << envergaduraAlas << " m" << endl;
        cout << "=============\n" << endl;
    }
};

// Clase Aguila hereda de Ave
class Aguila : public Ave {
public:
    // Constructor
    Aguila(string nombre, int edad, double peso, double envergaduraAlas)
        : Ave(nombre, edad, peso, envergaduraAlas) {}

    // Métodos sobrescritos
    void hacerSonido() const override {
        cout << "¡Screech! ¡Cri cri!" << endl;
    }

    void mostrarInfo() const override {
        cout << "=== ÁGUILA ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Peso: " << fixed << setprecision(2) << peso << " kg" << endl;
        cout << "Envergadura de alas: " << fixed << setprecision(2) << envergaduraAlas << " m" << endl;
        cout << "===============\n" << endl;
    }
};

// Ejemplo de uso
int main() {
    cout << "========================================" << endl;
    cout << "    JERARQUÍA DE ANIMALES" << endl;
    cout << "========================================\n" << endl;

    // Crear instancias de cada animal
    Perro perro("Rex", 5, 25, true);
    Gato gato("Whiskers", 3, 4.5, false);
    Loro loro("Tweety", 2, 0.5, 0.3);
    Aguila aguila("Libertad", 10, 4.5, 2.0);

    // Mostrar información y sonidos del Perro
    cout << "--- PERRO ---" << endl;
    perro.mostrarInfo();
    cout << "Sonido: ";
    perro.hacerSonido();
    cout << endl;

    // Mostrar información y sonidos del Gato
    cout << "--- GATO ---" << endl;
    gato.mostrarInfo();
    cout << "Sonido: ";
    gato.hacerSonido();
    cout << endl;

    // Mostrar información y sonidos del Loro
    cout << "--- LORO ---" << endl;
    loro.mostrarInfo();
    cout << "Sonido: ";
    loro.hacerSonido();
    cout << endl;

    // Mostrar información y sonidos del Águila
    cout << "--- ÁGUILA ---" << endl;
    aguila.mostrarInfo();
    cout << "Sonido: ";
    aguila.hacerSonido();
    cout << endl;

    // Pruebas adicionales - Modificar atributos
    cout << "========================================" << endl;
    cout << "    MODIFICACIONES CON SETTERS" << endl;
    cout << "========================================\n" << endl;

    perro.setEdad(6);
    perro.setPeso(28);
    cout << "Perro actualizado:" << endl;
    perro.mostrarInfo();

    loro.setEnvergaduraAlas(0.4);
    cout << "Loro actualizado:" << endl;
    loro.mostrarInfo();

    // Demostración de polimorfismo
    cout << "========================================" << endl;
    cout << "    DEMOSTRACIÓN DE POLIMORFISMO" << endl;
    cout << "========================================\n" << endl;

    Animal* animales[] = {&perro, &gato, &loro, &aguila};
    
    cout << "Todos los animales haciendo sonidos:\n" << endl;
    for (int i = 0; i < 4; i++) {
        animales[i]->hacerSonido();
    }

    cout << "\n--- Información de todos los animales (polimorfismo) ---\n" << endl;
    for (int i = 0; i < 4; i++) {
        animales[i]->mostrarInfo();
    }

    return 0;
}
