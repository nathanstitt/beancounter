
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


DROP SEQUENCE permissions_seq;
CREATE SEQUENCE permissions_seq;
DROP TABLE permissions;
CREATE TABLE permissions (
   id int default nextval('permissions_seq'),
   parent int NOT NULL,
   code int NOT NULL,
   module int NOT NULL,
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);


DROP SEQUENCE user_groups_seq;
CREATE SEQUENCE user_groups_seq;
DROP TABLE user_groups;
CREATE TABLE user_groups (
   id int default nextval('user_groups_seq'),
   usr int NOT NULL,
   grp int NOT NULL,
   PRIMARY KEY (id)
);

DROP SEQUENCE groups_seq;
CREATE SEQUENCE groups_seq;
DROP TABLE groups;
CREATE TABLE groups (
   id int default nextval('groups_seq'),
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);



DROP SEQUENCE perm_mappings_seq;
CREATE SEQUENCE perm_mappings_seq;
DROP TABLE perm_mappings;
CREATE TABLE perm_mappings (
   id int default nextval('perm_mappings_seq'),
   grp int NOT NULL,
   perm int NOT NULL,
   PRIMARY KEY (id)
);

ALTER TABLE user_groups ADD CONSTRAINT user_groupsusrfk FOREIGN KEY(usr) REFERENCES users(id) MATCH FULL;
ALTER TABLE user_groups ADD CONSTRAINT user_groupsgrpfk FOREIGN KEY(grp) REFERENCES groups(id) MATCH FULL;
ALTER TABLE log_enabled ADD CONSTRAINT log_enabledgrpfk FOREIGN KEY(grp) REFERENCES groups(id) MATCH FULL;
ALTER TABLE perm_mappings ADD CONSTRAINT perm_mappingsgrpfk FOREIGN KEY(grp) REFERENCES groups(id) MATCH FULL;