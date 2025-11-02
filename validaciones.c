/*
Este modulo tiene un conjunto de funciones para validar distintos tipos de
datos antes de ser insertados o actualizados en una base de datos MYSQL.
Su objeto es garantizar la integridad de los datos ingresados por el usuario
y prevenir errores comunes como formatos incorrectos, valores fuera de rango
o tipos incomplatibles.

Incluye validaciones especificos para campos como DPI, correo_electronico,
telefono, fechas
*/

//---------Bibliotecas-----------
#include "validaciones.h"
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


/* Valida si la cadena tiene solo digitos
*@param
*cadena: puntero a la cadena que se desea evaluar
*
*@return
*true si todos los caracteres son digitos
*false su contiene algun caracter no numerico o la cadena es vacia
*/

bool esNumero(const char *cadena) {
	if(cadena == NULL || strlen(cadena) == 0)
		return false;
    for (int i = 0; cadena[i]; i++)
        if (!isdigit(cadena[i])) return false;
    return true;
}


/* Determina si la cadena representa un numero decimal valido
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool esDecimal(const char *cadena) {
    if (cadena == NULL || strlen(cadena) == 0)
        return false;

    int punto = 0;
    int i = 0;

    // Permitir signo al inicio
    if (cadena[i] == '-' || cadena[i] == '+')
        i++;

    for (; cadena[i]; i++) {
        if (cadena[i] == '.') {
            if (punto++) return false; // más de un punto
            continue;
        }
        if (!isdigit(cadena[i])) return false;
    }

    // No puede ser solo "." o signo
    if (i == 0 || (i == 1 && (cadena[0] == '.' || cadena[0] == '-' || cadena[0] == '+')))
        return false;

    return true;
}

 
/* Valida que el DPI contenga exactamente 13 dígitos
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarDPI(const char *dpi) {
    return esNumero(dpi) && strlen(dpi) == 13;
}


/* Valida que la cadena solo contenga letras y espacios
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarTexto(const char *texto) {
	if(texto == NULL || strlen(texto) == 0)
		return false;
    for (int i = 0; texto[i]; i++)
        if (!isalpha(texto[i]) && texto[i] != ' ') return false;
    return true;
}

/* Verifica si una direccion de correo electronico tiene incluya @ y .
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarCorreo(const char *correo) {
	if(correo == NULL || strlen(correo) < 5 ) return false;
    const char *arroba = strchr(correo, '@');
    const char *punto = strrchr(correo, '.');

    // Debe tener '@' antes del ultimo '.'
    if (!arroba || !punto) return false;
    if (arroba > punto) return false;   // '@' debe ir antes del '.'
    if (arroba == correo) return false; // No puede empezar con '@'
    if (punto[1] == '\0') return false; // No puede terminar con '.'

    return true;
}


/* Valida que el telefono contenga exactamnte 8 digitos numericos
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarTelefono(const char *tel) {
    return esNumero(tel) && strlen(tel) == 8;
}

/* Valida que la cadena contenga una fecha con el formato YYYY-MM-DD y numeros
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarFecha(const char *fecha) {
    int y, m, d;
    if (sscanf(fecha, "%d-%d-%d", &y, &m, &d) != 3) return false;
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1 || d > 31) return false;
    return true;
}

/* Valida que la cadena contenga una fecha y hora (YYYY-MM-DD HH:MM:SS)
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarFechaHora(const char *fechaHora) {
    int y, m, d, H, M, S;
    if (sscanf(fechaHora, "%d-%d-%d %d:%d:%d", &y, &m, &d, &H, &M, &S) != 6)
        return false;
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1 || d > 31)
        return false;
    if (H < 0 || H > 23 || M < 0 || M > 59 || S < 0 || S > 59)
        return false;
    return true;
}

/* Valida que la cadena tenga formato HH:MM:SS con valores para horas, minutos y segundos
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarHora(const char *hora) {
    int H, M, S;
    if (sscanf(hora, "%d:%d:%d", &H, &M, &S) != 3)
        return false;
    if (H < 0 || H > 23 || M < 0 || M > 59 || S < 0 || S > 59)
        return false;
    return true;
}

/* Valida que el valor sea exactamente 0 o 1
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarBooleano(const char *valor){
	return strcmp(valor, "0") == 0 || strcmp(valor, "1") == 0;
}

/* Evalua si el tipo de dato SQL es de texto (CHAR, VARCHAR, TEXT)
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool esTipoTexto(const char *tipo) {
    return strstr(tipo, "char") || strstr(tipo, "text");
}

/* Evalua si el tipo de dato SQL es tipo fecha (DATE o TIME)
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool esTipoFecha(const char *tipo) {
    return strstr(tipo, "date") || strstr(tipo, "time");
}

/* Evalua si el tipo de dato SQL es numerico (INT, FLOAT, DOUBLE, DECIMAL)
*@param 
*cadena: puntero a la que cadena que se desea evaluar
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool esTipoNumerico(const char *tipo) {
    return strstr(tipo, "int") || strstr(tipo, "float") || strstr(tipo, "double") || strstr(tipo, "decimal");
}

/* Valida dinamicamente un valor de acuerdo con el tipo y nombre de columna 
*@param 
*tipo: tipo de dato SQL de la columna
*columna: nombre de la columna
*valor: valor que tiene la columna 
*
*@return 
*true si el formato es correcto
*false en caso contrario
*/
bool validarDatoDinamico(const char *tipo, const char *columna, const char *valor){
	if (strcmp(columna, "dpi") == 0) {
        if (!validarDPI(valor)) {
            printf("Error: DPI invalido (debe tener 13 digitos numericos).\n");
            return false;
        }
        return true;
    }

    if (strcmp(columna, "nombre") == 0 || strcmp(columna, "apellido") == 0) {
        if (!validarTexto(valor)) {
            printf("Error: Nombre/Apellido invalido (solo letras y espacios).\n");
            return false;
        }
        return true;
    }
    
    if (strcmp(columna, "correo_electronico") == 0) {
        if (!validarCorreo(valor)) {
            printf("Error: Correo electronico invalido.\n");
            return false;
        }
        return true;
    }

    if (strcmp(columna, "numero_telefono") == 0) {
        if (!validarTelefono(valor)) { // valida 8 digitos numericos
            printf("Error: Telefono invalido (debe tener 8 digitos numericos).\n");
            return false;
        }
        return true;
    }

    // Asumiendo que la columna de fecha se llama 'fecha_nacimiento'
    if (strcmp(columna, "fecha_nacimiento") == 0) {
        if (!validarFecha(valor)) {
            printf("Error: Formato de fecha invalido (debe ser YYYY-MM-DD).\n");
            return false;
        }
        return true;
    }
	
	if(strcmp(columna, "activo") == 0 || strcmp(columna, "masculino") == 0){
		if(!esNumero(valor)){
			printf("Error: El valor debe ser un numero (0 o 1).\n");
			return false;
		}
		return true;
	}	
	
	if(strcmp(columna, "membresia") == 0){
		if(!esNumero(valor)){
			printf("Error: El valor debe ser un numero mayor a 0.\n");
			return false;
		}
		if(atoi(valor) <= 0){
			printf("Error: El valor debe ser mayor que 0.\n");
			return false;
		}
		return true;
	}
	
	if (strncmp(tipo, "int", 3) == 0 || strncmp(tipo, "tinyint", 7) == 0 ||
        strncmp(tipo, "smallint", 8) == 0 || strncmp(tipo, "mediumint", 9) == 0) {
        if (!esNumero(valor)) {
            printf("Error: El valor debe ser un numero entero.\n");
            return false;
        }
        return true;
    }

    if (strncmp(tipo, "decimal", 7) == 0 || strncmp(tipo, "float", 5) == 0 ||
        strncmp(tipo, "double", 6) == 0) {
        if (!esDecimal(valor)) {
            printf("Error: El valor debe ser un numero decimal valido.\n");
            return false;
        }
        return true;
    }

    if (strncmp(tipo, "date", 4) == 0) {
        if (!validarFecha(valor)) {
            printf("Error: Fecha invalida (use formato YYYY-MM-DD).\n");
            return false;
        }
        return true;
    }

    if (strncmp(tipo, "datetime", 8) == 0 || strncmp(tipo, "timestamp", 9) == 0) {
        if (!validarFechaHora(valor)) {
            printf("Error: Fecha y hora invalidas (use formato YYYY-MM-DD HH:MM:SS).\n");
            return false;
        }
        return true;
    }

    // Si es VARCHAR, TEXT o ENUM, solo verificamos longitud
    if (strncmp(tipo, "varchar", 7) == 0 || strncmp(tipo, "text", 4) == 0 || strncmp(tipo, "enum", 4) == 0) {
        if (!validarTexto(valor)) {
            printf("Error: El campo no puede estar vacio.\n");
            return false;
        }
        return true;
    }

    //  Si no se reconocio el tipo, lo aceptamos por defecto
    return true;
		
}