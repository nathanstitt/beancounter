insert into modules (code,name,description) values ('CORE','Core Module','Holds core functionality for the application');
insert into permissions (id,parent,module,code,name,description) values (1,1,(select currval('modules_seq')),1,'Root','Root Permission');
select setval('permissions_seq',1);
insert into permissions (parent,module,code,name,description) values (
    ( select id from permissions where id=1 and parent=1 and code=1 ),
    (select currval('modules_seq')),
    5,'Core Module Master','Core Module Master');
insert into permissions (parent,module,code,name,description) values (
    (select id from permissions where code=5 and module=( select currval('modules_seq') ) ),
    (select currval('modules_seq')),8,'May Modify Permissions Tree','User Modify Permissions Tree');
insert into permissions (parent,module,code,name,description) values (
    (select id from permissions where code=5 and module=( select currval('modules_seq') ) ),
    (select currval('modules_seq')),10,'May Login','User may login');
insert into permissions (parent,module,code,name,description) values (
    (select id from permissions where code=5 and module=( select currval('modules_seq') ) ),
    (select currval('modules_seq')),15,'User Accounts Master','Perform anything related to user accounts');
insert into permissions (parent,module,code,name,description) values (
    (select id from permissions where code=15 and module=( select currval('modules_seq') ) ),
    (select currval('modules_seq')),20,'Modify','Modify User Accounts');
insert into permissions (parent,module,code,name,description) values (
    (select id from permissions where code=15 and module=( select currval('modules_seq') ) ),
    (select currval('modules_seq')),25,'Add','Add User Accounts');
