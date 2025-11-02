#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <stdbool.h> // Necesario para el tipo 'bool'
#include <string.h>  // Necesario para 'strlen', 'strchr', etc.
#include <ctype.h>   // Necesario para 'isdigit', 'isalpha'
#include <stdio.h>   // Necesario para 'sscanf' en validarFecha

/* Prototipos de las funciones de validación */

// Valida si la cadena tiene solo dígitos
bool esNumero(const char *cadena);

//Valida si es un numero decimal valido
bool esDecimal(const char *cadena);

// Valida DPI (solo numeros, 13 dígitos)
bool validarDPI(const char *dpi);

// Valida nombre o apellido (solo letras y espacios)
bool validarTexto(const char *texto);

// Valida correo electronico
bool validarCorreo(const char *correo);

// Valida teléfono (8 digitos numericos)
bool validarTelefono(const char *tel);

// Valida fecha (YYYY-MM-DD)
bool validarFecha(const char *fecha);

//Valida fecha y hora
bool validarFechaHora(const char *fechaHora);

//Valida hora
bool validarHora(const char *hora);

//Valida si es booleano
bool validarBooleano(const char *valor);

//verifica el tipo de dato sea texto
bool esTipoTexto(const char *tipo);

//verifica el tipo de dato sea date
bool esTipoFecha(const char *tipo);

//verficca el tipo de dato sea int, float, etc
bool esTipoNumerico(const char *tipo);

//Valida tipo de dato
bool validarDatoDinamico(const char *tipo_dato, const char *nombre_columna, const char *valor);

#endif // VALIDACIONES_H