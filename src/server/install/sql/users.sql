-- create root user acct. & group
insert into users ( login,password ) values ('root','');
insert into groups ( name,description ) values ('wheel','Trusted Uber Users');
insert into user_groups ( usr,grp ) values ( (select currval('users_seq')), (select currval('groups_seq')) );
insert into perm_mappings (grp,perm) values ( (select currval('groups_seq')),1 );

-- create normal user acct. and group
insert into users ( login,password ) values ('user','');
insert into groups ( name,description ) values ('users','Normal Users');
insert into user_groups ( usr,grp ) values ( (select currval('users_seq')), (select currval('groups_seq')) );

