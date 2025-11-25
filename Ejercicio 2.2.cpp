#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Clase base Empleado
class Empleado {
protected:
    string nombreCompleto;
    string numeroEmpleado;
    double salarioBase;

public:
    // Constructor
    Empleado(string nombre, string numero, double salario) {
        setNombreCompleto(nombre);
        setNumeroEmpleado(numero);
        setSalarioBase(salario);
    }

    // Getters
    string getNombreCompleto() const {
        return nombreCompleto;
    }

    string getNumeroEmpleado() const {
        return numeroEmpleado;
    }

    double getSalarioBase() const {
        return salarioBase;
    }

    // Setters
    void setNombreCompleto(string nombre) {
        nombreCompleto = nombre;
    }

    void setNumeroEmpleado(string numero) {
        numeroEmpleado = numero;
    }

    void setSalarioBase(double salario) {
        if (salario >= 0) {
            salarioBase = salario;
        } else {
            cout << "Error: El salario base debe ser no negativo" << endl;
            salarioBase = 0;
        }
    }

    // Método virtual para mostrar información
    virtual void mostrarInfo() const {
        cout << "--- Información del Empleado ---" << endl;
        cout << "Nombre: " << nombreCompleto << endl;
        cout << "Número de Empleado: " << numeroEmpleado << endl;
        cout << "Salario Base: $" << fixed << setprecision(2) << salarioBase << endl;
    }

    // Método virtual puro para calcular salario total
    virtual double calcularSalarioTotal() const = 0;

    virtual ~Empleado() {}
};

// Clase EmpleadoTiempoCompleto que hereda de Empleado
class EmpleadoTiempoCompleto : public Empleado {
private:
    string beneficios;
    double bono;

public:
    // Constructor
    EmpleadoTiempoCompleto(string nombre, string numero, double salario,
                           string beneficios, double bono)
        : Empleado(nombre, numero, salario) {
        setBeneficios(beneficios);
        setBono(bono);
    }

    // Getters
    string getBeneficios() const {
        return beneficios;
    }

    double getBono() const {
        return bono;
    }

    // Setters
    void setBeneficios(string ben) {
        beneficios = ben;
    }

    void setBono(double b) {
        if (b >= 0) {
            bono = b;
        } else {
            cout << "Error: El bono debe ser no negativo" << endl;
            bono = 0;
        }
    }

    // Calcular salario total: salarioBase + bono
    double calcularSalarioTotal() const override {
        return salarioBase + bono;
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "--- Información del Empleado a Tiempo Completo ---" << endl;
        cout << "Nombre: " << nombreCompleto << endl;
        cout << "Número de Empleado: " << numeroEmpleado << endl;
        cout << "Salario Base: $" << fixed << setprecision(2) << salarioBase << endl;
        cout << "Beneficios: " << beneficios << endl;
        cout << "Bono: $" << fixed << setprecision(2) << bono << endl;
        cout << "--------------------------------------------------" << endl;
    }
};

// Clase EmpleadoPorHoras que hereda de Empleado
class EmpleadoPorHoras : public Empleado {
private:
    int horasTrabajadas;
    double tarifaPorHora;

public:
    // Constructor
    EmpleadoPorHoras(string nombre, string numero, double salario,
                     int horas, double tarifa)
        : Empleado(nombre, numero, salario) {
        setHorasTrabajadas(horas);
        setTarifaPorHora(tarifa);
    }

    // Getters
    int getHorasTrabajadas() const {
        return horasTrabajadas;
    }

    double getTarifaPorHora() const {
        return tarifaPorHora;
    }

    // Setters
    void setHorasTrabajadas(int horas) {
        if (horas >= 0) {
            horasTrabajadas = horas;
        } else {
            cout << "Error: Las horas trabajadas no pueden ser negativas" << endl;
            horasTrabajadas = 0;
        }
    }

    void setTarifaPorHora(double tarifa) {
        if (tarifa >= 0) {
            tarifaPorHora = tarifa;
        } else {
            cout << "Error: La tarifa por hora debe ser no negativa" << endl;
            tarifaPorHora = 0;
        }
    }

    // Calcular salario total: horasTrabajadas × tarifaPorHora
    double calcularSalarioTotal() const override {
        return horasTrabajadas * tarifaPorHora;
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "--- Información del Empleado por Horas ---" << endl;
        cout << "Nombre: " << nombreCompleto << endl;
        cout << "Número de Empleado: " << numeroEmpleado << endl;
        cout << "Horas Trabajadas: " << horasTrabajadas << endl;
        cout << "Tarifa por Hora: $" << fixed << setprecision(2) << tarifaPorHora << endl;
        cout << "------------------------------------------" << endl;
    }
};

// Ejemplo de uso
int main() {
    cout << "=== SISTEMA DE EMPLEADOS ===" << endl << endl;

    // Crear un Empleado a Tiempo Completo
    EmpleadoTiempoCompleto emp1("Juan López", "001", 2000, "Seguro médico", 500);
    
    // Crear un Empleado por Horas
    EmpleadoPorHoras emp2("María García", "002", 0, 40, 15);

    // Mostrar información y salarios
    cout << "\n--- EMPLEADO 1 (Tiempo Completo) ---" << endl;
    emp1.mostrarInfo();
    cout << "Salario Total: $" << fixed << setprecision(2) << emp1.calcularSalarioTotal() << endl;

    cout << "\n--- EMPLEADO 2 (Por Horas) ---" << endl;
    emp2.mostrarInfo();
    cout << "Salario Total: $" << fixed << setprecision(2) << emp2.calcularSalarioTotal() << endl;

    // Pruebas adicionales
    cout << "\n=== PRUEBAS ADICIONALES ===" << endl << endl;

    // Crear más empleados
    EmpleadoTiempoCompleto emp3("Carlos Rodríguez", "003", 2500, "Seguro dental + vision", 750);
    EmpleadoPorHoras emp4("Ana Martínez", "004", 0, 35, 20);

    cout << "\n--- EMPLEADO 3 (Tiempo Completo) ---" << endl;
    emp3.mostrarInfo();
    cout << "Salario Total: $" << fixed << setprecision(2) << emp3.calcularSalarioTotal() << endl;

    cout << "\n--- EMPLEADO 4 (Por Horas) ---" << endl;
    emp4.mostrarInfo();
    cout << "Salario Total: $" << fixed << setprecision(2) << emp4.calcularSalarioTotal() << endl;

    // Modificar datos usando setters
    cout << "\n=== CAMBIOS CON SETTERS ===" << endl << endl;
    
    emp1.setBono(750);
    emp1.setBeneficios("Seguro médico + Seguro de vida");
    cout << "Empleado 1 actualizado:" << endl;
    emp1.mostrarInfo();
    cout << "Nuevo Salario Total: $" << fixed << setprecision(2) << emp1.calcularSalarioTotal() << endl;

    cout << endl;
    emp2.setHorasTrabajadas(45);
    emp2.setTarifaPorHora(18.50);
    cout << "Empleado 2 actualizado:" << endl;
    emp2.mostrarInfo();
    cout << "Nuevo Salario Total: $" << fixed << setprecision(2) << emp2.calcularSalarioTotal() << endl;

    // Comparación de salarios
    cout << "\n=== COMPARACIÓN DE SALARIOS ===" << endl << endl;
    cout << "Salario de Juan López: $" << fixed << setprecision(2) << emp1.calcularSalarioTotal() << endl;
    cout << "Salario de María García: $" << fixed << setprecision(2) << emp2.calcularSalarioTotal() << endl;
    
    if (emp1.calcularSalarioTotal() > emp2.calcularSalarioTotal()) {
        cout << "Juan López gana más que María García" << endl;
    } else if (emp2.calcularSalarioTotal() > emp1.calcularSalarioTotal()) {
        cout << "María García gana más que Juan López" << endl;
    } else {
        cout << "Ambos tienen el mismo salario" << endl;
    }

    return 0;
}
