#include <iostream>
#include <string>
using namespace std;

class Vehiculo {
private:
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

    // Método para mostrar información
    void mostrarInfo() const {
        cout << "--- Información del Vehículo ---" << endl;
        cout << "Marca: " << marca << endl;
        cout << "Modelo: " << modelo << endl;
        cout << "Año: " << ano << endl;
        cout << "Velocidad Máxima: " << velocidadMaxima << " km/h" << endl;
        cout << "--------------------------------" << endl;
    }

    // Método para acelerar
    void acelerar(double incremento) {
        if (incremento > 0) {
            velocidadMaxima += incremento;
            cout << "Aceleración: +" << incremento << " km/h" << endl;
        } else {
            cout << "Error: El incremento debe ser positivo" << endl;
        }
    }
};

// Ejemplo de uso
int main() {
    // Crear un vehículo
    Vehiculo auto1("Audi", "RS Q8", 2024, 180);
    
    // Mostrar información inicial
    auto1.mostrarInfo();
    
    // Acelerar
    auto1.acelerar(20);
    
    // Mostrar información después de acelerar
    auto1.mostrarInfo();

    cout << "\n--- Pruebas adicionales ---" << endl;
    
    // Prueba con validaciones
    Vehiculo auto2("Honda", "Civic", 1800, 200); // Año inválido
    auto2.mostrarInfo();
    
    Vehiculo auto3("BMW", "M3", 2024, -150); // Velocidad inválida
    auto3.mostrarInfo();
    
    return 0;
}
