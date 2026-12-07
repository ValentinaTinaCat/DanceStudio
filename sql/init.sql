SET search_path TO ds_STP_schema;

CREATE TABLE clients (
    client_id SERIAL PRIMARY KEY,
    client_name VARCHAR(100) NOT NULL,
    client_phone VARCHAR(11) UNIQUE NOT NULL,
    client_birthdate DATE NOT NULL,
	CHECK (age(CURRENT_DATE, client_birthdate) >= '16 years'));

CREATE TABLE trainers (
    trainer_id SERIAL PRIMARY KEY,
    trainer_name VARCHAR(100) NOT NULL,
    trainer_birthdate DATE NOT NULL,
    trainer_phone VARCHAR(11) UNIQUE NOT NULL,
    work_experience INT NOT NULL,
    CHECK (age(CURRENT_DATE, trainer_birthdate) >= '18 years'));

CREATE TABLE dance_style (
    style_id SERIAL PRIMARY KEY,
    style_name VARCHAR(100) UNIQUE NOT NULL,
    category VARCHAR(100),
    is_pair BOOLEAN NOT NULL DEFAULT FALSE);

CREATE TABLE trainer_styles (
    trainer_id INT REFERENCES trainers(trainer_id),
    style_id INT REFERENCES dance_style(style_id),
    style_experience INT NOT NULL,
    PRIMARY KEY (trainer_id, style_id));

CREATE TABLE schedule (
    schedule_id SERIAL PRIMARY KEY,
    trainer_id INT REFERENCES trainers(trainer_id),
    style_id INT REFERENCES dance_style(style_id),
    duration INT NOT NULL,
    start_time TIMESTAMP NOT NULL, CHECK (duration > 25));

CREATE TABLE booking (
    client_id INT REFERENCES clients(client_id),
    schedule_id INT REFERENCES schedule(schedule_id),
    status VARCHAR(50) NOT NULL DEFAULT 'Запись', CHECK (status IN ('Запись','Отмена')),
    payed boolean,
    PRIMARY KEY (client_id, schedule_id));