DROP TABLE IF EXISTS students;

CREATE TABLE students (
    id SERIAL PRIMARY KEY,
    full_name VARCHAR(255) NOT NULL,
    birth_date DATE NOT NULL,
    group_name VARCHAR(100) NOT NULL,
    email VARCHAR(255),
    phone VARCHAR(50)
);

INSERT INTO students (full_name, birth_date, group_name, email, phone)
VALUES
('Иванов Иван Иванович', '2003-04-15', 'ИС-21', 'ivanov@example.com', '+79990000001'),
('Петров Петр Петрович', '2002-09-10', 'ИС-21', 'petrov@example.com', '+79990000002'),
('Сидорова Анна Сергеевна', '2004-01-20', 'ПИ-22', 'sidorova@example.com', '+79990000003');
