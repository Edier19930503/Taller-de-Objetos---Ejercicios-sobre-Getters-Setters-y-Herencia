#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Clase base Cuenta
class Cuenta {
protected:
    string numeroCuenta;
    string propietario;
    double saldo;

public:
    // Constructor
    Cuenta(string numero, string prop, double saldoInicial) {
        setNumeroCuenta(numero);
        setPropietario(prop);
        setSaldo(saldoInicial);
    }

    // Getters
    string getNumeroCuenta() const {
        return numeroCuenta;
    }

    string getPropietario() const {
        return propietario;
    }

    double getSaldo() const {
        return saldo;
    }

    // Setters con validaciones
    void setNumeroCuenta(string numero) {
        numeroCuenta = numero;
    }

    void setPropietario(string prop) {
        propietario = prop;
    }

    void setSaldo(double s) {
        if (s >= 0) {
            saldo = s;
        } else {
            cout << "Error: El saldo no puede ser negativo" << endl;
            saldo = 0;
        }
    }

    // Métodos virtuales
    virtual void depositar(double monto) {
        if (monto > 0) {
            saldo += monto;
            cout << "Depósito de $" << fixed << setprecision(2) << monto << " realizado exitosamente" << endl;
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    virtual void retirar(double monto) {
        if (monto > 0) {
            if (saldo >= monto) {
                saldo -= monto;
                cout << "Retiro de $" << fixed << setprecision(2) << monto << " realizado exitosamente" << endl;
            } else {
                cout << "Error: Fondos insuficientes. Saldo actual: $" << fixed << setprecision(2) << saldo << endl;
            }
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    virtual void mostrarInfo() const {
        cout << "--- Información de la Cuenta ---" << endl;
        cout << "Número de Cuenta: " << numeroCuenta << endl;
        cout << "Propietario: " << propietario << endl;
        cout << "Saldo: $" << fixed << setprecision(2) << saldo << endl;
    }

    virtual ~Cuenta() {}
};

// Clase CuentaAhorro hereda de Cuenta
class CuentaAhorro : public Cuenta {
private:
    double tasaInteres;

public:
    // Constructor
    CuentaAhorro(string numero, string prop, double saldoInicial, double tasa)
        : Cuenta(numero, prop, saldoInicial) {
        setTasaInteres(tasa);
    }

    // Getters
    double getTasaInteres() const {
        return tasaInteres;
    }

    // Setters
    void setTasaInteres(double tasa) {
        if (tasa >= 0 && tasa <= 1) {
            tasaInteres = tasa;
        } else {
            cout << "Error: La tasa de interés debe estar entre 0 y 1" << endl;
            tasaInteres = 0;
        }
    }

    // Método para generar interés
    void generarInteres() {
        double interes = saldo * tasaInteres;
        saldo += interes;
        cout << "Interés generado: $" << fixed << setprecision(2) << interes << endl;
        cout << "Nuevo saldo: $" << fixed << setprecision(2) << saldo << endl;
    }

    // Métodos sobrescritos
    void depositar(double monto) override {
        if (monto > 0) {
            saldo += monto;
            cout << "[CUENTA AHORRO] Depósito de $" << fixed << setprecision(2) << monto 
                 << " realizado exitosamente" << endl;
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    void retirar(double monto) override {
        if (monto > 0) {
            if (saldo >= monto) {
                saldo -= monto;
                cout << "[CUENTA AHORRO] Retiro de $" << fixed << setprecision(2) << monto 
                     << " realizado exitosamente" << endl;
            } else {
                cout << "Error: Fondos insuficientes. Saldo actual: $" << fixed << setprecision(2) << saldo << endl;
            }
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    void mostrarInfo() const override {
        cout << "=== CUENTA AHORRO ===" << endl;
        cout << "Número de Cuenta: " << numeroCuenta << endl;
        cout << "Propietario: " << propietario << endl;
        cout << "Saldo: $" << fixed << setprecision(2) << saldo << endl;
        cout << "Tasa de Interés: " << fixed << setprecision(4) << (tasaInteres * 100) << "%" << endl;
        cout << "====================\n" << endl;
    }
};

// Clase CuentaCorriente hereda de Cuenta
class CuentaCorriente : public Cuenta {
private:
    double limiteDescubierto;
    double descubiertoActual;

public:
    // Constructor
    CuentaCorriente(string numero, string prop, double saldoInicial, double limite)
        : Cuenta(numero, prop, saldoInicial) {
        setLimiteDescubierto(limite);
        descubiertoActual = 0;
    }

    // Getters
    double getLimiteDescubierto() const {
        return limiteDescubierto;
    }

    double getDescubiertoActual() const {
        return descubiertoActual;
    }

    // Setters
    void setLimiteDescubierto(double limite) {
        if (limite >= 0) {
            limiteDescubierto = limite;
        } else {
            cout << "Error: El límite de descubierto no puede ser negativo" << endl;
            limiteDescubierto = 0;
        }
    }

    // Método para solicitar descubierto
    void solicitarDescubierto(double monto) {
        if (monto > 0 && monto <= limiteDescubierto - descubiertoActual) {
            descubiertoActual += monto;
            cout << "Descubierto de $" << fixed << setprecision(2) << monto << " aprobado" << endl;
            cout << "Descubierto utilizado: $" << fixed << setprecision(2) << descubiertoActual << endl;
        } else if (monto > limiteDescubierto - descubiertoActual) {
            cout << "Error: Descubierto insuficiente. Disponible: $" 
                 << fixed << setprecision(2) << (limiteDescubierto - descubiertoActual) << endl;
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    // Métodos sobrescritos
    void depositar(double monto) override {
        if (monto > 0) {
            if (descubiertoActual > 0) {
                double pagaDescubierto = min(monto, descubiertoActual);
                descubiertoActual -= pagaDescubierto;
                saldo += (monto - pagaDescubierto);
                cout << "[CUENTA CORRIENTE] Depósito de $" << fixed << setprecision(2) << monto 
                     << " realizado. Se canceló $" << fixed << setprecision(2) << pagaDescubierto 
                     << " del descubierto" << endl;
            } else {
                saldo += monto;
                cout << "[CUENTA CORRIENTE] Depósito de $" << fixed << setprecision(2) << monto 
                     << " realizado exitosamente" << endl;
            }
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    void retirar(double monto) override {
        if (monto > 0) {
            if (saldo >= monto) {
                saldo -= monto;
                cout << "[CUENTA CORRIENTE] Retiro de $" << fixed << setprecision(2) << monto 
                     << " realizado exitosamente" << endl;
            } else {
                double faltante = monto - saldo;
                if (faltante <= (limiteDescubierto - descubiertoActual)) {
                    saldo = 0;
                    descubiertoActual += faltante;
                    cout << "[CUENTA CORRIENTE] Retiro de $" << fixed << setprecision(2) << monto 
                         << " realizado usando descubierto" << endl;
                    cout << "Descubierto utilizado: $" << fixed << setprecision(2) << descubiertoActual << endl;
                } else {
                    cout << "Error: Fondos insuficientes incluso con descubierto. "
                         << "Disponible: $" << fixed << setprecision(2) 
                         << (saldo + limiteDescubierto - descubiertoActual) << endl;
                }
            }
        } else {
            cout << "Error: El monto debe ser positivo" << endl;
        }
    }

    void mostrarInfo() const override {
        cout << "=== CUENTA CORRIENTE ===" << endl;
        cout << "Número de Cuenta: " << numeroCuenta << endl;
        cout << "Propietario: " << propietario << endl;
        cout << "Saldo: $" << fixed << setprecision(2) << saldo << endl;
        cout << "Límite de Descubierto: $" << fixed << setprecision(2) << limiteDescubierto << endl;
        cout << "Descubierto Utilizado: $" << fixed << setprecision(2) << descubiertoActual << endl;
        cout << "Descubierto Disponible: $" << fixed << setprecision(2) 
             << (limiteDescubierto - descubiertoActual) << endl;
        cout << "=======================\n" << endl;
    }
};

// Ejemplo de uso
int main() {
    cout << "========================================" << endl;
    cout << "      SISTEMA BANCARIO" << endl;
    cout << "========================================\n" << endl;

    // Crear cuentas
    CuentaAhorro ahorros("123456", "Carlos", 5000, 0.02);
    CuentaCorriente corriente("789012", "Ana", 2000, 1000);

    // --- PRUEBAS CUENTA AHORRO ---
    cout << "\n========== CUENTA AHORRO ==========" << endl << endl;

    ahorros.mostrarInfo();

    cout << "Realizando depósito de $1000..." << endl;
    ahorros.depositar(1000);
    cout << endl;

    ahorros.mostrarInfo();

    cout << "Generando interés (2%)..." << endl;
    ahorros.generarInteres();
    cout << endl;

    ahorros.mostrarInfo();

    cout << "Realizando retiro de $2000..." << endl;
    ahorros.retirar(2000);
    cout << endl;

    ahorros.mostrarInfo();

    cout << "Generando interés nuevamente..." << endl;
    ahorros.generarInteres();
    cout << endl;

    ahorros.mostrarInfo();

    // --- PRUEBAS CUENTA CORRIENTE ---
    cout << "\n========== CUENTA CORRIENTE ========" << endl << endl;

    corriente.mostrarInfo();

    cout << "Realizando retiro de $2500 (usa descubierto)..." << endl;
    corriente.retirar(2500);
    cout << endl;

    corriente.mostrarInfo();

    cout << "Realizando depósito de $1500 (cancela parcialmente descubierto)..." << endl;
    corriente.depositar(1500);
    cout << endl;

    corriente.mostrarInfo();

    cout << "Solicitando $800 de descubierto..." << endl;
    corriente.solicitarDescubierto(800);
    cout << endl;

    corriente.mostrarInfo();

    // --- PRUEBAS ADICIONALES ---
    cout << "\n========== PRUEBAS ADICIONALES ========" << endl << endl;

    cout << "Intento de retirar más del disponible en cuenta corriente..." << endl;
    corriente.retirar(5000);
    cout << endl;

    cout << "Depositando $3000 en cuenta corriente..." << endl;
    corriente.depositar(3000);
    cout << endl;

    corriente.mostrarInfo();

    // --- DEMOSTRACIÓN DE POLIMORFISMO ---
    cout << "\n========== POLIMORFISMO ========" << endl << endl;

    Cuenta* cuentas[] = {&ahorros, &corriente};

    cout << "Información de todas las cuentas:\n" << endl;
    for (int i = 0; i < 2; i++) {
        cuentas[i]->mostrarInfo();
    }

    return 0;
}
