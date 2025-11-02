#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <mysql.h>
#include "validaciones.c"

#define HOST "localhost"
#define USER "root"
#define PASS "007"
#define DB "GESTION_GIMNASIO"

MYSQL *conn;

// ---------- Funciones generales ----------
void conectar() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("Error al inicializar la conexion.\n");
        exit(1);
    }
    if (!mysql_real_connect(conn, HOST, USER, PASS, DB, 0, NULL, 0)) {
        printf("Error de conexion: %s\n", mysql_error(conn));
        exit(1);
    }
    printf("Conexion exitosa a la base de datos.\n");
}

void ejecutarConsulta(const char *query, const char *nombreTabla) {
    
	if (mysql_query(conn, query)) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }
    mysql_set_character_set(conn, "utf8");
	mysql_query(conn, "SET NAMES utf8");
    

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) {
        printf("Operación realizada correctamente.\n");
        return;
    }

    int num_fields = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);

    // Calcular ancho máximo por columna (nombre o datos)
    unsigned long widths[num_fields];
    memset(widths, 0, sizeof(widths));

    MYSQL_ROW row;
    MYSQL_RES *copy = mysql_store_result(conn); // copia si quieres, pero aquí recorremos res directamente

    // Inicializar anchos con la longitud de los nombres de columna
    for (int i = 0; i < num_fields; i++) {
        widths[i] = strlen(fields[i].name);
    }

    // Calcular el máximo ancho en base a los datos
    while ((row = mysql_fetch_row(res))) {
        unsigned long *lengths = mysql_fetch_lengths(res);
        for (int i = 0; i < num_fields; i++) {
            if (lengths[i] > widths[i]) widths[i] = lengths[i];
        }
    }

    // Regresar el cursor al inicio del resultado
    mysql_data_seek(res, 0);

    printf("\n=== RESULTADOS DE '%s' ===\n", nombreTabla);

    // Encabezados
    for (int i = 0; i < num_fields; i++) {
        printf("%-*s  ", (int)widths[i], fields[i].name);
    }
    printf("\n");

    // Línea divisoria
    for (int i = 0; i < num_fields; i++) {
        for (unsigned long j = 0; j < widths[i] + 2; j++) printf("-");
    }
    printf("\n");

    // Filas de datos
    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%-*s  ", (int)widths[i], row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(res);
}

/**
* Selecciona un cantidad de registros genericos
* ingresando el nombre de la tabla
* luego verifica que la condicion where
*/
void seleccionarRegistros(const char *tabla) {
    MYSQL_RES *res;
    MYSQL_ROW row;

    char query[512];
    snprintf(query, sizeof(query), "DESCRIBE %s", tabla);
    if (mysql_query(conn, query)) {
        fprintf(stderr, "Error al describir la tabla '%s': %s\n", tabla, mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (!res) {
        fprintf(stderr, "Error al obtener resultado DESCRIBE: %s\n", mysql_error(conn));
        return;
    }

    int numCols = mysql_num_rows(res);
    char columnas[numCols][64];
    char tipos[numCols][64];
    int i = 0;

    printf("\n=== Columnas disponibles en la tabla '%s' ===\n", tabla);
    while ((row = mysql_fetch_row(res))) {
        strcpy(columnas[i], row[0]);
        strcpy(tipos[i], row[1]);
        printf("%d. %s (%s)\n", i + 1, columnas[i], tipos[i]);
        i++;
    }
    mysql_free_result(res);

    // === Selección de columnas ===
    char columnasSeleccionadas[256];
    printf("\nIngrese las columnas que desea mostrar (separadas por comas), o presione ENTER para todas: ");
    fgets(columnasSeleccionadas, sizeof(columnasSeleccionadas), stdin);
    columnasSeleccionadas[strcspn(columnasSeleccionadas, "\n")] = 0;

    char columnasFinales[256];
    if (strlen(columnasSeleccionadas) == 0)
        strcpy(columnasFinales, "*");
    else
        strcpy(columnasFinales, columnasSeleccionadas);

    // === Condición WHERE (opcional) ===
    char condicion[512] = "";
    printf("\nDesea aplicar una condicion WHERE? (ENTER = no, s = si): ");
    char respuesta[10];
    fgets(respuesta, sizeof(respuesta), stdin);
    respuesta[strcspn(respuesta, "\n")] = 0;

    if (strcasecmp(respuesta, "s") == 0 || strcasecmp(respuesta, "si") == 0 || strcasecmp(respuesta, "S") == 0) {
        printf("\nSeleccione una columna para la condicion:\n");
        for (int j = 0; j < numCols; j++)
            printf("%d. %s (%s)\n", j + 1, columnas[j], tipos[j]);

        char colOpcionStr[10];
        int colOpcion = 0;

        do {
            printf("Opcion: ");
            fgets(colOpcionStr, sizeof(colOpcionStr), stdin);
            colOpcionStr[strcspn(colOpcionStr, "\n")] = 0;
            if (!esNumero(colOpcionStr)) {
                printf("Debe ingresar un numero valido.\n");
                continue;
            }
            colOpcion = atoi(colOpcionStr);
        } while (colOpcion < 1 || colOpcion > numCols);

        const char *columnaCondicion = columnas[colOpcion - 1];
        const char *tipoColumna = tipos[colOpcion - 1];

        // === Verificar si el tipo admite rango ===
        if (esTipoFecha(tipoColumna) || esTipoNumerico(tipoColumna)) {
            printf("\nDesea buscar por rango para '%s'? (ENTER = no, s = si): ", columnaCondicion);
            char rangoResp[5];
            fgets(rangoResp, sizeof(rangoResp), stdin);
            rangoResp[strcspn(rangoResp, "\n")] = 0;

            if (strcasecmp(rangoResp, "s") == 0 || strcasecmp(rangoResp, "si") == 0) {
                char valor1[100], valor2[100];
                printf("Ingrese valor inicial: ");
                fgets(valor1, sizeof(valor1), stdin);
                valor1[strcspn(valor1, "\n")] = 0;
                printf("Ingrese valor final: ");
                fgets(valor2, sizeof(valor2), stdin);
                valor2[strcspn(valor2, "\n")] = 0;

                if (esTipoFecha(tipoColumna))
                    snprintf(condicion, sizeof(condicion), "WHERE %s BETWEEN '%s' AND '%s'", columnaCondicion, valor1, valor2);
                else
                    snprintf(condicion, sizeof(condicion), "WHERE %s BETWEEN %s AND %s", columnaCondicion, valor1, valor2);
            } else {
                // === Condición simple ===
                char valor[100];
                printf("Ingrese el valor para '%s': ", columnaCondicion);
                fgets(valor, sizeof(valor), stdin);
                valor[strcspn(valor, "\n")] = 0;

                if (esTipoTexto(tipoColumna) || esTipoFecha(tipoColumna))
                    snprintf(condicion, sizeof(condicion), "WHERE %s = '%s'", columnaCondicion, valor);
                else
                    snprintf(condicion, sizeof(condicion), "WHERE %s = %s", columnaCondicion, valor);
            }
        } else {
            // === Condición simple para texto ===
            char valor[100];
            printf("Ingrese el valor para '%s': ", columnaCondicion);
            fgets(valor, sizeof(valor), stdin);
            valor[strcspn(valor, "\n")] = 0;

            // Permitir búsqueda parcial tipo LIKE
            printf("Desea hacer busqueda parcial (LIKE)? (Enter = no, s = si): ");
            char likeResp[5];
            fgets(likeResp, sizeof(likeResp), stdin);
            likeResp[strcspn(likeResp, "\n")] = 0;

            if (strcasecmp(likeResp, "s") == 0 || strcasecmp(likeResp, "si") == 0)
                snprintf(condicion, sizeof(condicion), "WHERE %s LIKE '%%%s%%'", columnaCondicion, valor);
            else
                snprintf(condicion, sizeof(condicion), "WHERE %s = '%s'", columnaCondicion, valor);
        }
    }

    snprintf(query, sizeof(query), "SELECT %s FROM %s %s", columnasFinales, tabla, condicion);
	ejecutarConsulta(query, tabla);
}

/**
 * Inserta un registro genérico en cualquier tabla.
 * Pide al usuario un valor para cada columna (excepto la PK),
 * valida el tipo de dato y luego ejecuta la inserción.
 */
void ingresarRegistro(const char *tabla) {
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[512], input[256];
    char columnas[50][64], tipos[50][64];
    int numCols = 0;

    // Obtener columnas de la tabla
    sprintf(query, "SHOW COLUMNS FROM %s;", tabla);
    if (mysql_query(conn, query)) {
        printf("Error al obtener columnas: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    while ((row = mysql_fetch_row(res))) {
        strcpy(columnas[numCols], row[0]);
        strcpy(tipos[numCols], row[1]);
        numCols++;
    }
    mysql_free_result(res);

    // Construir sentencia INSERT
    char campos[512] = "";
    char valores[512] = "";

    for (int i = 0; i < numCols; i++) {
        // Omitir campos auto_increment
        if (strstr(tipos[i], "auto_increment")) continue;
        if (strcmp(columnas[i], "id") == 0) continue;

        printf("Ingrese valor para '%s' (%s): ", columnas[i], tipos[i]);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        // Validar valor
        if (!validarDatoDinamico(tipos[i], columnas[i], input)) {
            i--; // repetir si invalido
            continue;
        }

        // Concatenar al query
        strcat(campos, columnas[i]);
        if (esTipoNumerico(tipos[i]) || validarBooleano(input))
            sprintf(valores + strlen(valores), "%s,", input);
        else
            sprintf(valores + strlen(valores), "'%s',", input);
        strcat(campos, ",");
    }

    if (strlen(campos) > 0) campos[strlen(campos) - 1] = '\0';
    if (strlen(valores) > 0) valores[strlen(valores) - 1] = '\0';

    sprintf(query, "INSERT INTO %s (%s) VALUES (%s);", tabla, campos, valores);
    ejecutarConsulta(query, tabla);
}



//FUNCION ACTUALIZAR REGISTRO
/*
* Actualiza un registro generico en cualquier tabla.
*Pide al usuario el ID, la columna y el nuevo valor
*validando el tipo de dato antes de ejecutar
*
*/
void actualizarRegistro(const char *tabla) {
    char query[512], input[256];
    MYSQL_RES *res;
    MYSQL_ROW row;
    char columnas[50][64], tipos[50][64];
    int numCols = 0;

    // Mostrar registros existentes
    sprintf(query, "SELECT * FROM %s;", tabla);
    ejecutarConsulta(query, tabla);

    printf("\nIngrese el ID del registro a actualizar: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    if (!esNumero(input)) return;
    int id = atoi(input);

    // Obtener columnas
    sprintf(query, "SHOW COLUMNS FROM %s;", tabla);
    mysql_query(conn, query);
    res = mysql_store_result(conn);
    while ((row = mysql_fetch_row(res))) {
        strcpy(columnas[numCols], row[0]);
        strcpy(tipos[numCols], row[1]);
        numCols++;
    }
    mysql_free_result(res);

    // Construir query UPDATE
    char setClause[512] = "";
    for (int i = 0; i < numCols; i++) {
        if (strcmp(columnas[i], "id") == 0) continue;

        printf("Ingrese nuevo valor para '%s' (%s) o ENTER para mantener: ", columnas[i], tipos[i]);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0) continue;
        if (!validarDatoDinamico(tipos[i], columnas[i], input)) {
            i--;
            continue;
        }

        char temp[128];
        if (esTipoNumerico(tipos[i]) || validarBooleano(input))
            sprintf(temp, "%s=%s,", columnas[i], input);
        else
            sprintf(temp, "%s='%s',", columnas[i], input);
        strcat(setClause, temp);
    }

    if (strlen(setClause) == 0) {
        printf("No se realizaron cambios.\n");
        return;
    }

    setClause[strlen(setClause) - 1] = '\0';
    sprintf(query, "UPDATE %s SET %s WHERE id=%d;", tabla, setClause, id);
    ejecutarConsulta(query, tabla);
}


	
//FUNCION ELIMINAR REGISTRO
void eliminarRegistro(const char *tabla) {
    char query[256], input[32];

    // Mostrar registros
    sprintf(query, "SELECT * FROM %s;", tabla);
    ejecutarConsulta(query, tabla);

    printf("\nIngrese el ID del registro a eliminar: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    if (!esNumero(input)) {
        printf("ID inválido.\n");
        return;
    }

    // Eliminar según dependencias
    if (strcmp(tabla, "SOCIO") == 0) {
        sprintf(query, "DELETE FROM ACCESO WHERE socio_id=%s;", input);
        ejecutarConsulta(query, "ACCESO");
        sprintf(query, "DELETE FROM PAGO WHERE socio_id=%s;", input);
        ejecutarConsulta(query, "PAGO");
        sprintf(query, "DELETE FROM CLASE_SOCIO WHERE socio_id=%s;", input);
        ejecutarConsulta(query, "CLASE_SOCIO");
    }

    if (strcmp(tabla, "CLASE") == 0) {
        sprintf(query, "DELETE FROM CLASE_SOCIO WHERE clase_id=%s;", input);
        ejecutarConsulta(query, "CLASE_SOCIO");
    }

    if (strcmp(tabla, "MEMBRESIA") == 0) {
        sprintf(query, "DELETE FROM SOCIO WHERE membresia=%s;", input);
        ejecutarConsulta(query, "SOCIO");
    }

    sprintf(query, "DELETE FROM %s WHERE id=%s;", tabla, input);
    ejecutarConsulta(query, tabla);
}


// ---------- Menus especificos ----------
void menuSocio() {	
    int op;
    char query[1000], campos[500], condicion[200];
    int num_fields;
    MYSQL_RES *desc;
    MYSQL_FIELD *field;
    
    do {
        printf("\n--- MENU SOCIO ---\n");
        printf("1. Ver socios\n2. Insertar socio\n3. Actualizar socio\n4. Eliminar socio\n5. Volver\nSeleccione: ");
        
        char opcionStr[10];
		fgets(opcionStr, sizeof(opcionStr), stdin);
		opcionStr[strcspn(opcionStr, "\n")] = 0;
		if(!esNumero(opcionStr)){
			printf("Ingrese una ocpion del 1 al 4\n");
			op = 0;
		}else{
			op = atoi(opcionStr);
		}

        switch (op) {
            case 1: {
				
            	seleccionarRegistros("SOCIO");
				break;
			}
            case 2: {
            	ingresarRegistro("SOCIO");
                break;
            }
	    	case 3: {
	    		actualizarRegistro("SOCIO");
				break;	
	    
			}
            case 4: {
				eliminarRegistro("SOCIO");
                break;
            }
    	} 
	}while (op != 5);
}

void menuClase() {
    int op;
    char query[1000], condicion[200];
    do {
        printf("\n--- MENU CLASE ---\n");
        printf("1. Ver clases\n2. Insertar clase\n3. Actualizar clase\n4. Eliminar clase\n5. Volver\nSeleccione: ");
        
		char opcionStr[10];
		fgets(opcionStr, sizeof(opcionStr), stdin);
		opcionStr[strcspn(opcionStr, "\n")] = 0;
		if(!esNumero(opcionStr) ){
			printf("Ingrese una ocpion del 1 al 4.\n");
			op = 0;
		}else{
			op = atoi(opcionStr);
		}

        switch (op) {
            case 1:{
				
                seleccionarRegistros("CLASE");
                break;
        	}
			case 2: {
                
                ingresarRegistro("CLASE");
                break;
            }
            case 3:{
				
                actualizarRegistro("CLASE");
                break;
        	}
			case 4: {
			
                eliminarRegistro("CLASE");
                break;
        	}
        }
    } while (op != 5);
}

void menuMembresia() {
    int op;
    char query[500], condicion[200];
    do {
        printf("\n--- MENU MEMBRESIA ---\n");
        printf("1. Ver membresias\n2. Insertar membresia\n3. Actualizar membresia\n4. Eliminar membresia\n5. Volver\nSeleccione: ");
        
		char opcionStr[10];
		fgets(opcionStr, sizeof(opcionStr), stdin);
		opcionStr[strcspn(opcionStr, "\n")] = 0;
		if(!esNumero(opcionStr) ){
			printf("Ingrese una ocpion del 1 al 4.\n");
			op = 0;
		}else{
			op = atoi(opcionStr);
		}
        switch (op) {
            case 1:{
				
                seleccionarRegistros("MEMBRESIA");
                break;
            }
            case 2: {
                
                ingresarRegistro("MEMBRESIA");
                break;
            }
            case 3: {
				
                actualizarRegistro("MEMBRESIA");
                break;
            }
            case 4: {
				
                eliminarRegistro("MEMBRESIA");
                break;
            }
        }
    } while (op != 5);
}

void menuPago() {
    int op;
    char query[500], condicion[200];
    do {
        printf("\n--- MENU PAGO ---\n");
        printf("1. Ver pagos\n2. Insertar pago\n3. Actualizar pago\n4. Eliminar pago\n5. Volver\nSeleccione: ");
        
		char opcionStr[10];
		fgets(opcionStr, sizeof(opcionStr), stdin);
		opcionStr[strcspn(opcionStr, "\n")] = 0;
		if(!esNumero(opcionStr) ){
			printf("Ingrese una ocpion del 1 al 4.\n");
			op = 0;
		}else{
			op = atoi(opcionStr);
		}
		
        switch (op) {
            case 1:
                seleccionarRegistros("PAGO");
                break;
            case 2: {
                
                ingresarRegistro("PAGO");
                break;
            }
            case 3:
                
                actualizarRegistro("PAGO");
                break;
            case 4:
                
                eliminarRegistro("PAGO");
                break;
        }
    } while (op != 5);
}

void menuAcceso() {
    int op;
    char query[500], condicion[200];
    do {
        printf("\n--- MENU ACCESO ---\n");
        printf("1. Ver accesos\n2. Insertar acceso\n3. Actualizar acceso\n4. Eliminar acceso\n5. Volver\nSeleccione: ");
        char opcionStr[10];
		fgets(opcionStr, sizeof(opcionStr), stdin);
		opcionStr[strcspn(opcionStr, "\n")] = 0;
		if(!esNumero(opcionStr) ){
			printf("Ingrese una ocpion del 1 al 4.\n");
			op = 0;
		}else{
			op = atoi(opcionStr);
		}
		
        switch (op) {
            case 1:
                seleccionarRegistros("ACCESO");
                break;
            case 2: {
                
                ingresarRegistro("ACCESO");
                break;
            }
            case 3:
                
                actualizarRegistro("ACCESO");
                break;
            case 4:
                
                eliminarRegistro("ACCESO");
                break;
        }
    } while (op != 5);
}

// ---------- Menú principal ----------
void menuPrincipal() {
	char opcStr[10];
    int opcion;
    do {
        printf("\n========= GESTION GIMNASIO =========\n");
        printf("1. Gestionar Socios\n");
        printf("2. Gestionar Clases\n");
        printf("3. Gestionar Membresias\n");
        printf("4. Gestionar Pagos\n");
        printf("5. Gestionar Accesos\n");
        printf("6. Salir\nSeleccione una opcion: ");

        fgets(opcStr, sizeof(opcStr), stdin);
        opcStr[strcspn(opcStr, "\n")] = 0;
        
        if(!esNumero(opcStr)){
			printf("Ingrese una ocpion del 1 al 6.\n");
			opcion = 0;
		}else{
			opcion = atoi(opcStr);
		}

        switch(opcion) {
            case 1: menuSocio(); break;
            case 2: menuClase(); break;
            case 3: menuMembresia(); break;
            case 4: menuPago(); break;
            case 5: menuAcceso(); break;
            case 6:
                printf("Saliendo del sistema...\n");
                mysql_close(conn);
                exit(0);
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 6);
}

int main() {
    conectar();
    menuPrincipal();
    mysql_close(conn);
    return 0;
}
