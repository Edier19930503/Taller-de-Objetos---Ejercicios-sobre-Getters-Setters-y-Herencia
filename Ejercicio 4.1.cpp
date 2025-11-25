#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

// ==================== CLASE CURSO ====================
class Curso {
private:
    string codigo;
    string nombre;
    int creditos;
    string profesorAsignado;

public:
    // Constructor
    Curso(string cod, string nom, int cred, string prof)
        : codigo(cod), nombre(nom), creditos(cred), profesorAsignado(prof) {}

    // Getters
    string getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    int getCreditos() const { return creditos; }
    string getProfesorAsignado() const { return profesorAsignado; }

    // Setters
    void setCodigo(string cod) { codigo = cod; }
    void setNombre(string nom) { nombre = nom; }
    void setCreditos(int cred) { creditos = cred; }
    void setProfesorAsignado(string prof) { profesorAsignado = prof; }

    // Mostrar información del curso
    void mostrarInfo() const {
        cout << "  Código: " << codigo << " | Nombre: " << nombre
             << " | Créditos: " << creditos << " | Profesor: " << profesorAsignado << endl;
    }
};

// ==================== CLASE PERSONA (BASE) ====================
class Persona {
protected:
    string nombre;
    int edad;
    string cedula;

public:
    // Constructor
    Persona(string nom, int e, string ced) {
        setNombre(nom);
        setEdad(e);
        setCedula(ced);
    }

    // Getters
    string getNombre() const { return nombre; }
    int getEdad() const { return edad; }
    string getCedula() const { return cedula; }

    // Setters con validaciones
    void setNombre(string nom) { nombre = nom; }

    void setEdad(int e) {
        if (e >= 0 && e <= 120) {
            edad = e;
        } else {
            cout << "Error: La edad debe estar entre 0 y 120" << endl;
            edad = 0;
        }
    }

    void setCedula(string ced) { cedula = ced; }

    // Método virtual para mostrar información
    virtual void mostrarInfo() const {
        cout << "--- Información de la Persona ---" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Cédula: " << cedula << endl;
    }

    virtual ~Persona() {}
};

// ==================== CLASE ESTUDIANTE ====================
class Estudiante : public Persona {
private:
    string carrera;
    double promedio;
    int semestre;
    vector<Curso> cursosMatriculados;
    vector<double> calificaciones;

public:
    // Constructor
    Estudiante(string nom, int e, string ced, string car, double prom, int sem)
        : Persona(nom, e, ced) {
        setCarrera(car);
        setPromedio(prom);
        setSemestre(sem);
    }

    // Getters
    string getCarrera() const { return carrera; }
    double getPromedio() const { return promedio; }
    int getSemestre() const { return semestre; }

    // Setters
    void setCarrera(string car) { carrera = car; }

    void setPromedio(double prom) {
        if (prom >= 0 && prom <= 5.0) {
            promedio = prom;
        } else {
            cout << "Error: El promedio debe estar entre 0 y 5.0" << endl;
            promedio = 0;
        }
    }

    void setSemestre(int sem) {
        if (sem > 0 && sem <= 10) {
            semestre = sem;
        } else {
            cout << "Error: El semestre debe estar entre 1 y 10" << endl;
            semestre = 1;
        }
    }

    // Matricular un curso
    void matricularCurso(const Curso& curso) {
        cursosMatriculados.push_back(curso);
        cout << "Estudiante " << nombre << " matriculado en el curso: " 
             << curso.getNombre() << endl;
    }

    // Agregar calificación
    void agregarCalificacion(double calificacion) {
        if (calificacion >= 0 && calificacion <= 5.0) {
            calificaciones.push_back(calificacion);
            cout << "Calificación " << fixed << setprecision(2) << calificacion 
                 << " agregada" << endl;
        } else {
            cout << "Error: La calificación debe estar entre 0 y 5.0" << endl;
        }
    }

    // Calcular promedio actual
    double calcularPromedioActual() const {
        if (calificaciones.empty()) {
            return 0;
        }
        double suma = 0;
        for (double cal : calificaciones) {
            suma += cal;
        }
        return suma / calificaciones.size();
    }

    // Ver calificaciones
    void verCalificaciones() const {
        if (calificaciones.empty()) {
            cout << "No hay calificaciones registradas" << endl;
            return;
        }
        cout << "Calificaciones de " << nombre << ":" << endl;
        for (size_t i = 0; i < calificaciones.size(); i++) {
            cout << "  Calificación " << (i + 1) << ": " << fixed << setprecision(2) 
                 << calificaciones[i] << endl;
        }
    }

    // Ver cursos matriculados
    void verCursosMatriculados() const {
        if (cursosMatriculados.empty()) {
            cout << "No hay cursos matriculados" << endl;
            return;
        }
        cout << "Cursos matriculados por " << nombre << ":" << endl;
        for (const Curso& curso : cursosMatriculados) {
            curso.mostrarInfo();
        }
    }

    // Obtener número de créditos
    int calcularTotalCreditos() const {
        int total = 0;
        for (const Curso& curso : cursosMatriculados) {
            total += curso.getCreditos();
        }
        return total;
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "\n=== INFORMACIÓN DEL ESTUDIANTE ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Cédula: " << cedula << endl;
        cout << "Carrera: " << carrera << endl;
        cout << "Semestre: " << semestre << endl;
        cout << "Promedio Histórico: " << fixed << setprecision(2) << promedio << endl;
        cout << "Promedio Actual: " << fixed << setprecision(2) << calcularPromedioActual() << endl;
        cout << "Total Créditos Matriculados: " << calcularTotalCreditos() << endl;
        cout << "==================================\n" << endl;
    }
};

// ==================== CLASE PROFESOR ====================
class Profesor : public Persona {
private:
    string especialidad;
    int anosExperiencia;
    int numeroEstudiantes;
    vector<string> horarioDisponible; // "08:00", "10:00", etc.

public:
    // Constructor
    Profesor(string nom, int e, string ced, string esp, int anos, int numEst)
        : Persona(nom, e, ced) {
        setEspecialidad(esp);
        setAnosExperiencia(anos);
        setNumeroEstudiantes(numEst);
        inicializarHorario();
    }

    // Getters
    string getEspecialidad() const { return especialidad; }
    int getAnosExperiencia() const { return anosExperiencia; }
    int getNumeroEstudiantes() const { return numeroEstudiantes; }

    // Setters
    void setEspecialidad(string esp) { especialidad = esp; }

    void setAnosExperiencia(int anos) {
        if (anos >= 0 && anos <= 50) {
            anosExperiencia = anos;
        } else {
            cout << "Error: Los años de experiencia deben estar entre 0 y 50" << endl;
            anosExperiencia = 0;
        }
    }

    void setNumeroEstudiantes(int numEst) {
        if (numEst >= 0 && numEst <= 200) {
            numeroEstudiantes = numEst;
        } else {
            cout << "Error: El número de estudiantes debe estar entre 0 y 200" << endl;
            numeroEstudiantes = 0;
        }
    }

    // Inicializar horario disponible
    void inicializarHorario() {
        horarioDisponible = {"08:00", "10:00", "12:00", "14:00", "16:00"};
    }

    // Verificar disponibilidad a una hora específica
    bool estaDisponible(int horaDelDia) const {
        // horaDelDia: 8, 10, 12, 14, 16
        vector<int> horasDisponibles = {8, 10, 12, 14, 16};
        return find(horasDisponibles.begin(), horasDisponibles.end(), horaDelDia) 
               != horasDisponibles.end();
    }

    // Obtener próxima hora disponible
    void mostrarHorarioDisponible() const {
        cout << "Horario disponible del profesor " << nombre << ":" << endl;
        for (const string& hora : horarioDisponible) {
            cout << "  - " << hora << endl;
        }
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "\n=== INFORMACIÓN DEL PROFESOR ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Cédula: " << cedula << endl;
        cout << "Especialidad: " << especialidad << endl;
        cout << "Años de Experiencia: " << anosExperiencia << endl;
        cout << "Número de Estudiantes: " << numeroEstudiantes << endl;
        cout << "==================================\n" << endl;
    }
};

// ==================== CLASE PERSONAL ====================
class Personal : public Persona {
private:
    string puesto;
    string departamento;
    double salario;
    double bono;

public:
    // Constructor
    Personal(string nom, int e, string ced, string pue, string dep, double sal)
        : Persona(nom, e, ced) {
        setPuesto(pue);
        setDepartamento(dep);
        setSalario(sal);
        bono = 0;
    }

    // Getters
    string getPuesto() const { return puesto; }
    string getDepartamento() const { return departamento; }
    double getSalario() const { return salario; }
    double getBono() const { return bono; }

    // Setters
    void setPuesto(string pue) { puesto = pue; }
    void setDepartamento(string dep) { departamento = dep; }

    void setSalario(double sal) {
        if (sal >= 0) {
            salario = sal;
        } else {
            cout << "Error: El salario no puede ser negativo" << endl;
            salario = 0;
        }
    }

    void setBono(double b) {
        if (b >= 0) {
            bono = b;
        } else {
            cout << "Error: El bono no puede ser negativo" << endl;
            bono = 0;
        }
    }

    // Calcular salario mensual (salario + bono)
    double calcularSalarioMensual() const {
        return salario + bono;
    }

    // Asignar bono anual y calcular salario mensual
    void asignarBono(double bonoAnual) {
        bono = bonoAnual / 12;
    }

    // Calcular salario anual
    double calcularSalarioAnual() const {
        return (salario * 12) + (bono * 12);
    }

    // Método mostrarInfo() sobrescrito
    void mostrarInfo() const override {
        cout << "\n=== INFORMACIÓN DEL PERSONAL ===" << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Edad: " << edad << " años" << endl;
        cout << "Cédula: " << cedula << endl;
        cout << "Puesto: " << puesto << endl;
        cout << "Departamento: " << departamento << endl;
        cout << "Salario Base: $" << fixed << setprecision(2) << salario << endl;
        cout << "Bono Mensual: $" << fixed << setprecision(2) << bono << endl;
        cout << "Salario Total Mensual: $" << fixed << setprecision(2) 
             << calcularSalarioMensual() << endl;
        cout << "==================================\n" << endl;
    }
};

// ==================== MAIN ====================
int main() {
    cout << "========================================" << endl;
    cout << "  SISTEMA INTEGRAL DE GESTIÓN ACADÉMICA" << endl;
    cout << "========================================\n" << endl;

    // --- CREAR PROFESORES ---
    cout << "\n========== CREANDO PROFESORES ==========" << endl;
    Profesor profesor1("Dr. Juan Martínez", 45, "1001234567", "Programación", 15, 45);
    Profesor profesor2("Dra. María López", 38, "1002345678", "Matemáticas", 12, 50);

    profesor1.mostrarInfo();
    profesor2.mostrarInfo();

    // --- CREAR ESTUDIANTES ---
    cout << "\n========== CREANDO ESTUDIANTES ==========" << endl;
    Estudiante estudiante1("Carlos Rodríguez", 20, "1003456789", "Ingeniería Informática", 3.8, 3);
    Estudiante estudiante2("Ana García", 19, "1004567890", "Ingeniería Informática", 4.2, 3);

    estudiante1.mostrarInfo();
    estudiante2.mostrarInfo();

    // --- CREAR CURSOS ---
    cout << "\n========== CREANDO CURSOS ==========" << endl;
    Curso curso1("INF201", "Programación en C++", 3, "Dr. Juan Martínez");
    Curso curso2("INF202", "Estructuras de Datos", 4, "Dr. Juan Martínez");
    Curso curso3("MAT101", "Cálculo I", 4, "Dra. María López");

    cout << "Curso 1 creado:" << endl;
    curso1.mostrarInfo();
    cout << "Curso 2 creado:" << endl;
    curso2.mostrarInfo();
    cout << "Curso 3 creado:" << endl;
    curso3.mostrarInfo();

    // --- MATRICULAR CURSOS ---
    cout << "\n========== MATRICULANDO ESTUDIANTES ==========" << endl;
    estudiante1.matricularCurso(curso1);
    estudiante1.matricularCurso(curso2);
    estudiante2.matricularCurso(curso1);
    estudiante2.matricularCurso(curso3);

    // --- AGREGAR CALIFICACIONES ---
    cout << "\n========== AGREGANDO CALIFICACIONES ==========" << endl;
    cout << "\nCalificaciones de Carlos Rodríguez:" << endl;
    estudiante1.agregarCalificacion(4.5);
    estudiante1.agregarCalificacion(4.2);

    cout << "\nCalificaciones de Ana García:" << endl;
    estudiante2.agregarCalificacion(4.8);
    estudiante2.agregarCalificacion(4.6);

    // --- VER INFORMACIÓN ACTUALIZADA ---
    cout << "\n========== INFORMACIÓN ACTUALIZADA ==========" << endl;
    estudiante1.mostrarInfo();
    estudiante1.verCursosMatriculados();
    estudiante1.verCalificaciones();

    estudiante2.mostrarInfo();
    estudiante2.verCursosMatriculados();
    estudiante2.verCalificaciones();

    // --- VERIFICAR DISPONIBILIDAD DE PROFESOR ---
    cout << "\n========== DISPONIBILIDAD DE PROFESORES ==========" << endl;
    cout << "\nProfesor: " << profesor1.getNombre() << endl;
    profesor1.mostrarHorarioDisponible();

    cout << "\nVerificando disponibilidad:" << endl;
    cout << "¿Disponible a las 08:00? " << (profesor1.estaDisponible(8) ? "Sí" : "No") << endl;
    cout << "¿Disponible a las 09:00? " << (profesor1.estaDisponible(9) ? "Sí" : "No") << endl;
    cout << "¿Disponible a las 14:00? " << (profesor1.estaDisponible(14) ? "Sí" : "No") << endl;
    cout << "¿Disponible a las 18:00? " << (profesor1.estaDisponible(18) ? "Sí" : "No") << endl;

    // --- CREAR PERSONAL ---
    cout << "\n========== CREANDO PERSONAL ==========" << endl;
    Personal personal1("Roberto Sánchez", 35, "1005678901", "Coordinador Académico", "Académica", 1500);
    Personal personal2("Laura Fernández", 28, "1006789012", "Secretaria", "Administrativa", 900);

    personal1.mostrarInfo();
    personal2.mostrarInfo();

    // --- ASIGNAR BONOS ---
    cout << "\n========== ASIGNANDO BONOS ==========" << endl;
    personal1.asignarBono(3000); // Bono anual de $3000
    personal2.asignarBono(1200); // Bono anual de $1200

    cout << "Salarios actualizados:" << endl;
    personal1.mostrarInfo();
    personal2.mostrarInfo();

    // --- CÁLCULOS SALARIALES ---
    cout << "\n========== CÁLCULOS SALARIALES ==========" << endl;
    cout << "\n" << personal1.getNombre() << " (" << personal1.getPuesto() << "):" << endl;
    cout << "  Salario Mensual: $" << fixed << setprecision(2) 
         << personal1.calcularSalarioMensual() << endl;
    cout << "  Salario Anual: $" << fixed << setprecision(2) 
         << personal1.calcularSalarioAnual() << endl;

    cout << "\n" << personal2.getNombre() << " (" << personal2.getPuesto() << "):" << endl;
    cout << "  Salario Mensual: $" << fixed << setprecision(2) 
         << personal2.calcularSalarioMensual() << endl;
    cout << "  Salario Anual: $" << fixed << setprecision(2) 
         << personal2.calcularSalarioAnual() << endl;

    // --- DEMOSTRACIÓN DE POLIMORFISMO ---
    cout << "\n========== POLIMORFISMO: MOSTRANDO TODA LA INFORMACIÓN ==========" << endl;
    Persona* personas[] = {&profesor1, &profesor2, &estudiante1, &estudiante2, &personal1, &personal2};

    for (int i = 0; i < 6; i++) {
        personas[i]->mostrarInfo();
    }

    cout << "\n========== FIN DEL PROGRAMA ==========" << endl;

    return 0;
}
