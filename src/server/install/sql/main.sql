\connect template1

drop database omniturtle;

create database omniturtle;

\connect omniturtle

-- create the tables
\i tables.sql

-- add default permissions
\i permissions.sql

-- add default users
\i users.sql


