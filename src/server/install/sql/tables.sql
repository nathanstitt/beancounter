
CREATE SEQUENCE modules_seq;
CREATE TABLE modules (
   id int default nextval('modules_seq'),
   code text NOT NULL,
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX modules_index1 ON modules(code);
