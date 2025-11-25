#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
// Definición de la clase Producto
class Producto {
private:
    string codigo;
    string nombre;
    double precio;
    int cantidad;

public:
    // Se crea Constructor
    Producto(string codigo, string nombre, double precio, int cantidad) {
        this->codigo = codigo;
        this->nombre = nombre;
        setPrecio(precio);
        setCantidad(cantidad);
    }

    // Getters
    string getCodigo() const {
        return codigo;
    }

    string getNombre() const {
        return nombre;
    }

    double getPrecio() const {
        return precio;
    }

    int getCantidad() const {
        return cantidad;
    }

    // Setters con validaciones
    void setCodigo(string c) {
        codigo = c;
    }

    void setNombre(string n) {
        nombre = n;
    }

    void setPrecio(double p) {
        if (p >= 0) {
            precio = p;
        } else {
            cout << "Error: El precio no puede ser negativo" << endl;
            precio = 0;
        }
    }

    void setCantidad(int c) {
        if (c >= 0) {
            cantidad = c;
        } else {
            cout << "Error: La cantidad no puede ser negativa" << endl;
            cantidad = 0;
        }
    }

    // Método para calcular el valor total
    double calcularValorTotal() const {
        return precio * cantidad;
    }

    // Método para aplicar descuento (porcentaje)
    void aplicarDescuento(double porcentaje) {
        if (porcentaje > 0 && porcentaje <= 100) {
            double descuento = precio * (porcentaje / 100.0);
            precio -= descuento;
            cout << "Descuento aplicado: " << porcentaje << "%" << endl;
            cout << "Nuevo precio: $" << fixed << setprecision(2) << precio << endl;
        } else {
            cout << "Error: El porcentaje debe estar entre 0 y 100" << endl;
        }
    }

    // Método para mostrar información
    void mostrarInfo() const {
        cout << "\n--- Información del Producto ---" << endl;
        cout << "Código: " << codigo << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Precio: $" << fixed << setprecision(2) << precio << endl;
        cout << "Cantidad: " << cantidad << endl;
        cout << "Valor Total: $" << fixed << setprecision(2) << calcularValorTotal() << endl;
        cout << "--------------------------------" << endl;
    }
};

// Ejemplo de uso
int main() {
    // Crear un producto
    Producto laptop("001", "Laptop HP", 850.00, 5);
    
    // Mostrar información inicial
    laptop.mostrarInfo();
    
    // Mostrar valor total
    cout << "Valor total del inventario: $" << fixed << setprecision(2) 
         << laptop.calcularValorTotal() << endl;
    
    // Aplicar descuento
    laptop.aplicarDescuento(10); // 10% de descuento
    
    // Mostrar información después del descuento
    laptop.mostrarInfo();

    cout << "\n--- Pruebas adicionales ---" << endl;
    
    // Prueba con validaciones
    Producto mouse("002", "Mouse Logitech", -25.00, 10); // Precio negativo
    mouse.mostrarInfo();
    
    Producto teclado("003", "Teclado Mecánico", 150.00, -5); // Cantidad negativa
    teclado.mostrarInfo();
    
    // Prueba con descuento inválido
    cout << "\nIntentando aplicar descuento inválido:" << endl;
    laptop.aplicarDescuento(150); // Descuento mayor a 100%
    
    // Crear otro producto
    cout << "\n--- Otro ejemplo ---" << endl;
    Producto monitor("004", "Monitor Samsung 27\"", 300.00, 3);
    monitor.mostrarInfo();
    monitor.aplicarDescuento(15);
    monitor.mostrarInfo();
    
    return 0;
}
