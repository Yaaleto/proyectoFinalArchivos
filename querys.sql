drop database GESTION_GIMNASIO;
create database GESTION_GIMNASIO;
USE GESTION_GIMNASIO;
set NAMES utf8mb4;
CREATE TABLE MEMBRESIA (
	id INT AUTO_INCREMENT NOT NULL PRIMARY KEY,
    nombre VARCHAR(50), 
    beneficios TEXT, 
    precio DECIMAL(10,2) NOT NULL,
    duracion_dias TINYINT NOT NULL
);

CREATE TABLE SOCIO (
	id INT AUTO_INCREMENT NOT NULL PRIMARY KEY,
    dpi VARCHAR(13),
    nombre VARCHAR(40),
   apellido VARCHAR(40),
   masculino BOOLEAN,
   correo_electronico VARCHAR(70),
   numero_telefono INTEGER NOT NULL,
   fecha_nacimiento DATE,
   activo BOOLEAN,
   membresia INT NOT NULL,
   FOREIGN KEY (membresia) REFERENCES MEMBRESIA(id)
);

CREATE TABLE CLASE (
	id INT AUTO_INCREMENT NOT NULL PRIMARY KEY,
    nombre VARCHAR(50),
    descripcion TEXT,
    cupo INT,
    horario TIME,
    dia_semana ENUM('Lunes', 'Martes', 'Miercoles', 'Jueves', 'Viernes', 'Sabado'),
    duracion_minutos TINYINT,
    instructor VARCHAR(60) 
);

CREATE TABLE CLASE_SOCIO (
	id INT AUTO_INCREMENT NOT NULL PRIMARY KEY,
    socio_id INT NOT NULL,
    clase_id INT NOT NULL,
    fecha_inscripcion DATETIME,
    FOREIGN KEY (socio_id) REFERENCES SOCIO(id),
    FOREIGN KEY (clase_id) REFERENCES CLASE(id)
);

CREATE TABLE PAGO (
	id INT AUTO_INCREMENT NOT NULL PRIMARY KEY,
    socio_id INT NOT NULL, 
    tipo_pago VARCHAR(35),
    monto DECIMAL(10,2) NOT NULL,
    fecha DATETIME,
    FOREIGN KEY (socio_id) REFERENCES SOCIO(id)
);

CREATE TABLE ACCESO (
	id INT AUTO_INCREMENT NOT NULL PRIMARY KEY,
    socio_id INT NOT NULL,
    fecha_hora DATETIME,
    FOREIGN KEY (socio_id) REFERENCES SOCIO(id)
);

INSERT INTO MEMBRESIA (nombre, beneficios, precio, duracion_dias) VALUES
( 'Clásica', 'Tienes acceso al gimansio una vez al día', 150.00, 30),
( 'Black', 'Tienes acceso al gimansio dos veces al día', 210.00, 30),
( 'Premium', 'Beneficios de la membresia black y acceso a las sillas de masaje', 280.00, 30),
( 'VIP', 'Beneficios de la Membresía Premium y acceso a la piscina olímpica', 350.00, 30);

INSERT INTO SOCIO (dpi, nombre, apellido, masculino, correo_electronico, numero_telefono, fecha_nacimiento, activo, membresia) VALUES
( '01', 'Yahir', 'Zabaleta', 1, 'yayu@gmail.com', 84564320, '2003-03-04', 1, 3),
( '02', 'Alejandra', 'Villatoro', 0, 'vale@outllok.com', 45782145, '2004-07-10', 1, 2),
( '03', 'Rodrigo', 'Posadas', 1, 'rodrigo@gmail.com', 74321540, '2000-03-04', 1, 1),
( '04', 'Manuel', 'Pérez', 1, 'manuel@gmail.com', 36521124, '1999-09-23', 0, 4);

INSERT INTO CLASE (nombre, descripcion, cupo, horario, dia_semana, duracion_minutos, instructor)VALUES
    ('Spinning', 'Clase que requiere bicicletas estacionarias', 10 , '07:00:00', 'Lunes', 45, 'Oliver'),
    ('Zumba', 'Clase de baile que incluye movimientos rápidos y constantes', 12, '18:30:00', 'Martes', 50, 'Fernanda'),
    ('Functional', 'Clase con ejercicios de alta intensidad', 15,'06:30:00', 'Jueves', 50,'Daniel'),
    ('Yoga', 'Clase con estiramientos para relajar', 8, '08:00:00', 'Viernes', 35, 'Mónica');
    
INSERT INTO CLASE_SOCIO (socio_id, clase_id, fecha_inscripcion)VALUES
(1, 1, '2025-09-12'),
(1, 3, '2025-04-06'),
(2, 2, '2025-06-20'),
(3, 4, '2025-10-29');

INSERT INTO PAGO (socio_id, tipo_pago, monto, fecha)VALUES
(1, 'Efectivo', 280.00,'2025-10-01 05:30:35' ),
(2, 'Transferencia', 210, '2025-10-15 16:34:00'),
(3, 'Tarjeta', 150, '2025-10-20 08:24:15');

INSERT INTO ACCESO (socio_id, fecha_hora) VALUES
(1, '2025-10-29 06:45:13'),
(2, '2025-10-28 08:13:14'),
(3, '2025-10-25 15:25:19');





    
    






