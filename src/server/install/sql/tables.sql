
CREATE SEQUENCE modules_seq;
CREATE TABLE modules (
   id int default nextval('modules_seq'),
   code text NOT NULL,
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX modules_index1 ON modules(code);


DROP SEQUENCE users_seq;
CREATE SEQUENCE users_seq;
DROP TABLE users;
CREATE TABLE users (
   id int default nextval('users_seq'),
   login text NOT NULL,
   password text NOT NULL,
   last_login timestamp NOT NULL,
   created_on timestamp NOT NULL,
   disabled boolean NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX users_index1 ON users(login);
