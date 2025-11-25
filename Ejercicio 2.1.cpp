#include <iostream>
#include <string>
using namespace std;

// Clase base Vehiculo
class Vehiculo {
protected:
    string marca;
    string modelo;
    int ano;
    double velocidadMaxima;

public:
    // Constructor
    Vehiculo(string marca, string modelo, int ano, double velocidadMaxima) {
        setMarca(marca);
        setModelo(modelo);
        setAno(ano);
        setVelocidadMaxima(velocidadMaxima);
    }

    // Getters
    string getMarca() const {
        return marca;
    }

    string getModelo() const {
        return modelo;
    }

    int getAno() const {
        return ano;
    }

    double getVelocidadMaxima() const {
        return velocidadMaxima;
    }

    // Setters con validaciones
    void setMarca(string m) {
        marca = m;
    }

    void setModelo(string md) {
        modelo = md;
    }

    void setAno(int a) {
        if (a > 1886) {
            ano = a;
        } else {
            cout << "Error: El año debe ser mayor a 1886" << endl;
            ano = 1886;
        }
    }

    void setVelocidadMaxima(double v) {
        if (v > 0) {
            velocidadMaxima = v;
        } else {
            cout << "Error: La velocidad máxima debe ser positiva" << endl;
            velocidadMaxima = 0;
        }
    }

    // Método virtual para mostrar información
    virtual void mostrarInfo() const {
        cout << "--- Información del Vehículo ---" << endl;
        cout << "Marca: " << marca << endl;
        cout << "Modelo: " << modelo << endl;
        cout << "Año: " << ano << endl;
        cout << "Velocidad Máxima: " << velocidadMaxima << " km/h" << endl;
    }

    virtual ~Vehiculo() {}
};

// Clase Auto que hereda de Vehiculo
class Auto : public Vehiculo {
private:
    int numeroPuertas;
    string tipoCombustible;

public:
    // Constructor
    Auto(string marca, string modelo, int ano, double velocidadMaxima,
         int numeroPuertas, string tipoCombustible)
        : Vehiculo(marca, modelo, ano, velocidadMaxima) {
        setNumeroPuertas(numeroPuertas);
        setTipoCombustible(tipoCombustible);
    }

    // Getters
    int getNumeroPuertas() const {
        return numeroPuertas;
    }

    string getTipoCombustible() const {
        return tipoCombustible;
    }

    // Setters
    void setNumeroPuertas(int puertas) {
        if (puertas > 0 && puertas <= 8) {
            numeroPuertas = puertas;
        } else {
            cout << "Error: El número de puertas debe estar entre 1 y 8" << endl;
            numeroPuertas = 4;
        }
    }

    void setTipoCombustible(string tipo) {
        tipoCombustible = tipo;
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "--- Información del Auto ---" << endl;
        cout << "Marca: " << marca << endl;
        cout << "Modelo: " << modelo << endl;
        cout << "Año: " << ano << endl;
        cout << "Velocidad Máxima: " << velocidadMaxima << " km/h" << endl;
        cout << "Número de Puertas: " << numeroPuertas << endl;
        cout << "Tipo de Combustible: " << tipoCombustible << endl;
        cout << "-----------------------------" << endl;
    }
};

// Clase Motocicleta que hereda de Vehiculo
class Motocicleta : public Vehiculo {
private:
    bool tieneAlarón;
    int cilindrada;

public:
    // Constructor
    Motocicleta(string marca, string modelo, int ano, double velocidadMaxima,
                bool tieneAlarón, int cilindrada)
        : Vehiculo(marca, modelo, ano, velocidadMaxima) {
        setTieneAlarón(tieneAlarón);
        setCilindrada(cilindrada);
    }

    // Getters
    bool getTieneAlarón() const {
        return tieneAlarón;
    }

    int getCilindrada() const {
        return cilindrada;
    }

    // Setters
    void setTieneAlarón(bool alarón) {
        tieneAlarón = alarón;
    }

    void setCilindrada(int cc) {
        if (cc > 0) {
            cilindrada = cc;
        } else {
            cout << "Error: La cilindrada debe ser positiva" << endl;
            cilindrada = 0;
        }
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "--- Información de la Motocicleta ---" << endl;
        cout << "Marca: " << marca << endl;
        cout << "Modelo: " << modelo << endl;
        cout << "Año: " << ano << endl;
        cout << "Velocidad Máxima: " << velocidadMaxima << " km/h" << endl;
        cout << "¿Tiene Alerón?: " << (tieneAlarón ? "Sí" : "No") << endl;
        cout << "Cilindrada: " << cilindrada << " cc" << endl;
        cout << "-------------------------------------" << endl;
    }
};

// Ejemplo de uso
int main() {
    // Crear un Auto
    Auto miAuto("Ford", "Mustang", 2023, 220, 4, "Gasolina");
    
    // Crear una Motocicleta
    Motocicleta miMoto("Harley-Davidson", "Sportster", 2023, 200, true, 1200);

    // Mostrar información
    cout << "\n=== INFORMACIÓN DE LOS VEHÍCULOS ===" << endl << endl;
    
    miAuto.mostrarInfo();
    cout << endl;
    
    miMoto.mostrarInfo();

    // Pruebas adicionales
    cout << "\n=== PRUEBAS ADICIONALES ===" << endl << endl;
    
    // Acceso a getters del Auto
    cout << "Auto - Número de puertas: " << miAuto.getNumeroPuertas() << endl;
    cout << "Auto - Tipo de combustible: " << miAuto.getTipoCombustible() << endl;
    cout << endl;

    // Acceso a getters de la Motocicleta
    cout << "Motocicleta - ¿Tiene alerón?: " << (miMoto.getTieneAlarón() ? "Sí" : "No") << endl;
    cout << "Motocicleta - Cilindrada: " << miMoto.getCilindrada() << " cc" << endl;
    cout << endl;

    // Modificar propiedades usando setters
    cout << "=== CAMBIOS CON SETTERS ===" << endl << endl;
    miAuto.setTipoCombustible("Diésel");
    miAuto.setNumeroPuertas(5);
    cout << "Auto actualizado:" << endl;
    miAuto.mostrarInfo();
    cout << endl;

    miMoto.setCilindrada(1500);
    miMoto.setTieneAlarón(false);
    cout << "Motocicleta actualizada:" << endl;
    miMoto.mostrarInfo();

    return 0;
}
