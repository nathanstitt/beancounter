                /* SQL DDL file written by Dia 0.89 */

   /* See http://www.lysator.liu.se/~alla/dia/dia.html for more */

CREATE SEQUENCE gl_trans_seq;
CREATE TABLE gl_trans (
   id int default nextval('gl_trans_seq'),
   date datetime NOT NULL,
   period int NOT NULL,
   isopen bool NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_entries_seq;
CREATE TABLE gl_entries (
   id int default nextval('gl_entries_seq'),
   transaction_id int NOT NULL,
   entry_type int NOT NULL,
   account int NOT NULL,
   amount money NOT NULL,
   description text NOT NULL,
   isdebit bool NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_entry_typ_seq;
CREATE TABLE gl_entry_typ (
   id int default nextval('gl_entry_typ_seq'),
   description text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vendors_seq;
CREATE TABLE vendors (
   id int default nextval('vendors_seq'),
   vendor text NOT NULL,
   name text NOT NULL,
   address int NOT NULL,
   primary_buyer int NOT NULL,
   industry int NOT NULL,
   entered datetime NOT NULL,
   terms int NOT NULL,
   gl_acct int NOT NULL,
   website text NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX vendors_index1 ON vendors(vendor);
CREATE UNIQUE INDEX vendors_index2 ON vendors(name);


CREATE TABLE inv_attrib (
   id int NOT NULL,
   item_id int NOT NULL,
   attribute int NOT NULL,
   present_order int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inv_prices_seq;
CREATE TABLE inv_prices (
   id int default nextval('inv_prices_seq'),
   item int NOT NULL,
   level int NOT NULL,
   price numeric NOT NULL,
   start_dte datetime NULL,
   end_dte datetime NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX inv_prices_index1 ON inv_prices(item);
CREATE UNIQUE INDEX inv_prices_index2 ON inv_prices(level);


CREATE SEQUENCE customers_seq;
CREATE TABLE customers (
   id int default nextval('customers_seq'),
   code text NOT NULL,
   name text NOT NULL,
   price_level int NOT NULL,
   primary_addr int NOT NULL,
   salesman int NULL,
   tax_rate int NOT NULL,
   entered datetime NOT NULL,
   cred_limit numeric NOT NULL,
   gl_acct int NULL,
   website text NULL,
   terms int NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX customers_index1 ON customers(code);
CREATE UNIQUE INDEX customers_index2 ON customers(name);


CREATE SEQUENCE inv_price_lev_seq;
CREATE TABLE inv_price_lev (
   id int default nextval('inv_price_lev_seq'),
   name text NOT NULL,
   sort_order int NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX inv_price_lev_index1 ON inv_price_lev(sort_order);


CREATE SEQUENCE inv_locations_seq;
CREATE TABLE inv_locations (
   id int default nextval('inv_locations_seq'),
   name text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inv_bins_seq;
CREATE TABLE inv_bins (
   id int default nextval('inv_bins_seq'),
   name text NOT NULL,
   location int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inv_qty_seq;
CREATE TABLE inv_qty (
   id int default nextval('inv_qty_seq'),
   item int NOT NULL,
   bin int NOT NULL,
   location int NOT NULL,
   qty numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vendor_items_seq;
CREATE TABLE vendor_items (
   id int default nextval('vendor_items_seq'),
   vpart_no text NOT NULL,
   inv_item int NOT NULL,
   attrib int NOT NULL,
   attrib_val int NOT NULL,
   name text NOT NULL,
   vendor int NOT NULL,
   gl_acc int NOT NULL,
   price numeric NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX vendor_items_index1 ON vendor_items(vpart_no);


CREATE SEQUENCE gl_acc_type_seq;
CREATE TABLE gl_acc_type (
   id int default nextval('gl_acc_type_seq'),
   description text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_acc_seq;
CREATE TABLE gl_acc (
   id int default nextval('gl_acc_seq'),
   type int NOT NULL,
   description text NOT NULL,
   tid text NOT NULL,
   isactive bool NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE purchase_order_seq;
CREATE TABLE purchase_order (
   id int default nextval('purchase_order_seq'),
   vendor int NOT NULL,
   open bool NOT NULL,
   eta datetime NOT NULL,
   placed datetime NOT NULL,
   placed_by int NOT NULL,
   gl_trans int NOT NULL,
   sub_total numeric NOT NULL,
   shipping numeric NOT NULL,
   tax numeric NOT NULL,
   total numeric NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX purchase_order_index1 ON purchase_order(open);
CREATE UNIQUE INDEX purchase_order_index2 ON purchase_order(vendor);


CREATE SEQUENCE sales_orders_seq;
CREATE TABLE sales_orders (
   id int default nextval('sales_orders_seq'),
   placed datetime NOT NULL,
   open bool NULL,
   cust int NOT NULL,
   placed_by int NOT NULL,
   gl_trans int NOT NULL,
   sub_total numeric NOT NULL,
   shipping numeric NOT NULL,
   tax numeric NOT NULL,
   total numeric NOT NULL,
   pay_method int NOT NULL,
   pay_value text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE so_items_seq;
CREATE TABLE so_items (
   id int default nextval('so_items_seq'),
   order_id int NOT NULL,
   item int NOT NULL,
   qty int NOT NULL,
   shipped int NOT NULL,
   price numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE so_shipments_seq;
CREATE TABLE so_shipments (
   id int default nextval('so_shipments_seq'),
   dte datetime NOT NULL,
   cost numeric NOT NULL,
   sono int NOT NULL,
   tracking text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inv_unitms_seq;
CREATE TABLE inv_unitms (
   id int default nextval('inv_unitms_seq'),
   name text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inventory_seq;
CREATE TABLE inventory (
   id int default nextval('inventory_seq'),
   item text NOT NULL,
   add_dte datetime NOT NULL,
   active bool NOT NULL,
   descrip text NOT NULL,
   gl_acc int NOT NULL,
   unitms int NOT NULL,
   orderpt int NOT NULL,
   orderqty int NOT NULL,
   geared_to int NOT NULL,
   primary_cat int NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX inventory_index1 ON inventory(item);


CREATE SEQUENCE people_seq;
CREATE TABLE people (
   id int default nextval('people_seq'),
   first_name text NOT NULL,
   last_name text NOT NULL,
   middle_name text NULL,
   surname text NULL,
   title text NULL,
   address int NULL,
   last_modified timestamp NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE addresses_seq;
CREATE TABLE addresses (
   id int default nextval('addresses_seq'),
   line_one text NOT NULL,
   line_two text NULL,
   city text NOT NULL,
   territory int NOT NULL,
   country int NOT NULL,
   postal_code int NOT NULL,
   last_modified timestamp NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE industries_seq;
CREATE TABLE industries (
   id int default nextval('industries_seq'),
   name text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE payment_terms_seq;
CREATE TABLE payment_terms (
   id int default nextval('payment_terms_seq'),
   name text NOT NULL,
   days_due int NOT NULL,
   disc_days int NOT NULL,
   perc_disc int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE tax_rates_seq;
CREATE TABLE tax_rates (
   id int default nextval('tax_rates_seq'),
   name text NOT NULL,
   percent int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE comments_seq;
CREATE TABLE comments (
   id int default nextval('comments_seq'),
   title text NOT NULL,
   comment text NOT NULL,
   dte datetime NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_comments_seq;
CREATE TABLE cust_comments (
   id int default nextval('cust_comments_seq'),
   customer int NOT NULL,
   comment int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE item_comments_seq;
CREATE TABLE item_comments (
   id int default nextval('item_comments_seq'),
   item int NOT NULL,
   comment int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE crm_contact_seq;
CREATE TABLE crm_contact (
   id int default nextval('crm_contact_seq'),
   customer int NULL,
   caller int NOT NULL,
   spoke_to int NOT NULL,
   dte datetime NOT NULL,
   subj int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE people_email_seq;
CREATE TABLE people_email (
   id int default nextval('people_email_seq'),
   person int NOT NULL,
   address text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_contacts_seq;
CREATE TABLE cust_contacts (
   id int default nextval('cust_contacts_seq'),
   customer int NOT NULL,
   person int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vend_contacts_seq;
CREATE TABLE vend_contacts (
   id int default nextval('vend_contacts_seq'),
   vendor int NOT NULL,
   person int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_years_seq;
CREATE TABLE gl_years (
   id int default nextval('gl_years_seq'),
   open bool NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_periods_seq;
CREATE TABLE gl_periods (
   id int default nextval('gl_periods_seq'),
   year int NOT NULL,
   begining datetime NOT NULL,
   finish datetime NOT NULL,
   open bool NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_holds_seq;
CREATE TABLE cust_holds (
   id int default nextval('cust_holds_seq'),
   customer int NOT NULL,
   new_order bool NOT NULL,
   ship bool NOT NULL,
   approval int NOT NULL,
   placed_by int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE po_items_seq;
CREATE TABLE po_items (
   id int default nextval('po_items_seq'),
   po_id int NOT NULL,
   item int NOT NULL,
   qty int NOT NULL,
   shipped int NOT NULL,
   price numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_phone_seq;
CREATE TABLE cust_phone (
   id int default nextval('cust_phone_seq'),
   cust int NOT NULL,
   number text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_fax_seq;
CREATE TABLE cust_fax (
   id int default nextval('cust_fax_seq'),
   cust int NOT NULL,
   number text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE people_phone_seq;
CREATE TABLE people_phone (
   id int default nextval('people_phone_seq'),
   person int NOT NULL,
   number text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE people_fax_seq;
CREATE TABLE people_fax (
   id int default nextval('people_fax_seq'),
   person int NOT NULL,
   number text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vend_phone_seq;
CREATE TABLE vend_phone (
   id int default nextval('vend_phone_seq'),
   vendor int NOT NULL,
   number text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vend_fax_seq;
CREATE TABLE vend_fax (
   id int default nextval('vend_fax_seq'),
   vendor int NOT NULL,
   number text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE pay_types_seq;
CREATE TABLE pay_types (
   id int default nextval('pay_types_seq'),
   type text NOT NULL,
   descrip text NOT NULL,
   category int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_pay_typ_seq;
CREATE TABLE cust_pay_typ (
   id int default nextval('cust_pay_typ_seq'),
   customer int NOT NULL,
   pay_type int NOT NULL,
   PRIMARY KEY (id)
);


CREATE TABLE attributes (
   id int NOT NULL,
   name text NOT NULL,
   PRIMARY KEY (id)
);


CREATE TABLE attrib_vals (
   id int NOT NULL,
   value text NOT NULL,
   PRIMARY KEY (id)
);


CREATE TABLE inv_attrib_vals (
   id int NOT NULL,
   attrib int NOT NULL,
   value int NOT NULL,
   add_cost numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_industry_seq;
CREATE TABLE cust_industry (
   id int default nextval('cust_industry_seq'),
   customer int NOT NULL,
   industry int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE so_item_attrib_seq;
CREATE TABLE so_item_attrib (
   id int default nextval('so_item_attrib_seq'),
   item int NOT NULL,
   attrib int NOT NULL,
   attrib_val int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE item_recommend_seq;
CREATE TABLE item_recommend (
   id int default nextval('item_recommend_seq'),
   item int NOT NULL,
   recommend int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE cust_addresses_seq;
CREATE TABLE cust_addresses (
   id int default nextval('cust_addresses_seq'),
   customer int NOT NULL,
   address int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE groups_seq;
CREATE TABLE groups (
   id int default nextval('groups_seq'),
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE permissions_seq;
CREATE TABLE permissions (
   id int default nextval('permissions_seq'),
   parent int NOT NULL,
   code int NOT NULL,
   module int NOT NULL,
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE user_groups_seq;
CREATE TABLE user_groups (
   id int default nextval('user_groups_seq'),
   usr int NOT NULL,
   grp int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE perm_mappings_seq;
CREATE TABLE perm_mappings (
   id int default nextval('perm_mappings_seq'),
   grp int NOT NULL,
   perm int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE log_ojbs_seq;
CREATE TABLE log_ojbs (
   id int default nextval('log_ojbs_seq'),
   ojb_name text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE log_enabled_seq;
CREATE TABLE log_enabled (
   id int default nextval('log_enabled_seq'),
   grp int NOT NULL,
   log int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE logs_seq;
CREATE TABLE logs (
   id int default nextval('logs_seq'),
   person int NOT NULL,
   log int NOT NULL,
   occured datetime NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_period_budget_seq;
CREATE TABLE gl_period_budget (
   id int default nextval('gl_period_budget_seq'),
   period int NOT NULL,
   gl_acc int NOT NULL,
   budget numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE mime_types_seq;
CREATE TABLE mime_types (
   id int default nextval('mime_types_seq'),
   content_type text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE item_cont_mng_seq;
CREATE TABLE item_cont_mng (
   id int default nextval('item_cont_mng_seq'),
   item text NOT NULL,
   content int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE content_mng_seq;
CREATE TABLE content_mng (
   id int default nextval('content_mng_seq'),
   name text NOT NULL,
   content text NOT NULL,
   mime_type int NOT NULL,
   category int NOT NULL,
   create_dte datetime NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inv_categories_seq;
CREATE TABLE inv_categories (
   id int default nextval('inv_categories_seq'),
   item int NOT NULL,
   category int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE categories_seq;
CREATE TABLE categories (
   id int default nextval('categories_seq'),
   tid text NOT NULL,
   name text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vend_shipments_seq;
CREATE TABLE vend_shipments (
   id int default nextval('vend_shipments_seq'),
   purchase_order int NOT NULL,
   dte datetime NOT NULL,
   tracking text NOT NULL,
   cost numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE vendor_buyers_seq;
CREATE TABLE vendor_buyers (
   id int default nextval('vendor_buyers_seq'),
   vender int NOT NULL,
   buyer int NOT NULL,
   PRIMARY KEY (id)
);


CREATE TABLE attrib_disregard (
   id int NOT NULL,
   attribute int NOT NULL,
   attrib_val int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE territory_seq;
CREATE TABLE territory (
   id int default nextval('territory_seq'),
   region text NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX territory_index1 ON territory(region);


CREATE SEQUENCE pay_category_seq;
CREATE TABLE pay_category (
   id int default nextval('pay_category_seq'),
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE gl_period_tot_seq;
CREATE TABLE gl_period_tot (
   id int default nextval('gl_period_tot_seq'),
   gl_acc int NOT NULL,
   gl_period int NOT NULL,
   total numeric NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE content_cats_seq;
CREATE TABLE content_cats (
   id int default nextval('content_cats_seq'),
   name text NOT NULL,
   descrip text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE salesmen_pc_seq;
CREATE TABLE salesmen_pc (
   id int default nextval('salesmen_pc_seq'),
   saleman int NOT NULL,
   post_code int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE flags_seq;
CREATE TABLE flags (
   id int default nextval('flags_seq'),
   flag int NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE inv_flags_seq;
CREATE TABLE inv_flags (
   id int default nextval('inv_flags_seq'),
   item int NOT NULL,
   flag int NOT NULL,
   PRIMARY KEY (id)
);


CREATE TABLE inv_inputs (
   id int NOT NULL,
   item_id int NOT NULL,
   description text NOT NULL,
   max_length int NOT NULL,
   present_order int NOT NULL,
   mandatory bool NOT NULL,
   PRIMARY KEY (id)
);


CREATE TABLE so_item_input (
   id int NOT NULL,
   input int NOT NULL,
   sono int NOT NULL,
   val text NOT NULL,
   PRIMARY KEY (id)
);


CREATE SEQUENCE users_seq;
CREATE TABLE users (
   id int default nextval('users_seq'),
   login text NOT NULL,
   password text NOT NULL,
   last_login timestamp default now(),
   created_on timestamp default now(),
   disabled boolean NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX users_index1 ON users(login);


CREATE SEQUENCE countries_seq;
CREATE TABLE countries (
   id int default nextval('countries_seq'),
   country text NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX countries_index1 ON countries(country);


CREATE SEQUENCE modules_seq;
CREATE TABLE modules (
   id int default nextval('modules_seq'),
   code text NOT NULL,
   name text NOT NULL,
   description text NOT NULL,
   PRIMARY KEY (id)
);
CREATE UNIQUE INDEX modules_index1 ON modules(code);


ALTER TABLE inv_qty ADD CONSTRAINT inv_qtyitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE inv_bins ADD CONSTRAINT inv_binslocationfk FOREIGN KEY(location) REFERENCES inv_locations(id) MATCH FULL;
ALTER TABLE inv_qty ADD CONSTRAINT inv_qtybinfk FOREIGN KEY(bin) REFERENCES inv_bins(id) MATCH FULL;
ALTER TABLE inv_qty ADD CONSTRAINT inv_qtylocationfk FOREIGN KEY(location) REFERENCES inv_locations(id) MATCH FULL;
ALTER TABLE so_items ADD CONSTRAINT so_itemsitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE inv_attrib ADD CONSTRAINT inv_attribitem_idfk FOREIGN KEY(item_id) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE customers ADD CONSTRAINT customersprice_levelfk FOREIGN KEY(price_level) REFERENCES inv_price_lev(id) MATCH FULL;
ALTER TABLE so_shipments ADD CONSTRAINT so_shipmentssonofk FOREIGN KEY(sono) REFERENCES sales_orders(id) MATCH FULL;
ALTER TABLE so_items ADD CONSTRAINT so_itemsshippedfk FOREIGN KEY(shipped) REFERENCES so_shipments(id) MATCH FULL;
ALTER TABLE so_items ADD CONSTRAINT so_itemsorder_idfk FOREIGN KEY(order_id) REFERENCES sales_orders(id) MATCH FULL;
ALTER TABLE sales_orders ADD CONSTRAINT sales_orderscustfk FOREIGN KEY(cust) REFERENCES customers(id) MATCH FULL;
ALTER TABLE vendor_items ADD CONSTRAINT vendor_itemsgl_accfk FOREIGN KEY(gl_acc) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE vendor_items ADD CONSTRAINT vendor_itemsvendorfk FOREIGN KEY(vendor) REFERENCES vendors(id) MATCH FULL;
ALTER TABLE inv_prices ADD CONSTRAINT inv_pricesitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE inventory ADD CONSTRAINT inventorygl_accfk FOREIGN KEY(gl_acc) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE gl_entries ADD CONSTRAINT gl_entriesentry_typefk FOREIGN KEY(entry_type) REFERENCES gl_entry_typ(id) MATCH FULL;
ALTER TABLE gl_entries ADD CONSTRAINT gl_entriestransaction_idfk FOREIGN KEY(transaction_id) REFERENCES gl_trans(id) MATCH FULL;
ALTER TABLE gl_acc ADD CONSTRAINT gl_acctypefk FOREIGN KEY(type) REFERENCES gl_acc_type(id) MATCH FULL;
ALTER TABLE inventory ADD CONSTRAINT inventoryunitmsfk FOREIGN KEY(unitms) REFERENCES inv_unitms(id) MATCH FULL;
ALTER TABLE gl_entries ADD CONSTRAINT gl_entriesaccountfk FOREIGN KEY(account) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE cust_contacts ADD CONSTRAINT cust_contactspersonfk FOREIGN KEY(person) REFERENCES people(id) MATCH FULL;
ALTER TABLE customers ADD CONSTRAINT customersprimary_addrfk FOREIGN KEY(primary_addr) REFERENCES addresses(id) MATCH FULL;
ALTER TABLE people ADD CONSTRAINT peopleaddressfk FOREIGN KEY(address) REFERENCES addresses(id) MATCH FULL;
ALTER TABLE customers ADD CONSTRAINT customerssalesmanfk FOREIGN KEY(salesman) REFERENCES people(id) MATCH FULL;
ALTER TABLE inventory ADD CONSTRAINT inventorygeared_tofk FOREIGN KEY(geared_to) REFERENCES industries(id) MATCH FULL;
ALTER TABLE customers ADD CONSTRAINT customerstermsfk FOREIGN KEY(terms) REFERENCES payment_terms(id) MATCH FULL;
ALTER TABLE customers ADD CONSTRAINT customerstax_ratefk FOREIGN KEY(tax_rate) REFERENCES tax_rates(id) MATCH FULL;
ALTER TABLE customers ADD CONSTRAINT customersgl_acctfk FOREIGN KEY(gl_acct) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE cust_comments ADD CONSTRAINT cust_commentscommentfk FOREIGN KEY(comment) REFERENCES comments(id) MATCH FULL;
ALTER TABLE cust_comments ADD CONSTRAINT cust_commentsidfk FOREIGN KEY(id) REFERENCES customers(id) MATCH FULL;
ALTER TABLE item_comments ADD CONSTRAINT item_commentsitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE item_comments ADD CONSTRAINT item_commentscommentfk FOREIGN KEY(comment) REFERENCES comments(id) MATCH FULL;
ALTER TABLE crm_contact ADD CONSTRAINT crm_contactcustomerfk FOREIGN KEY(customer) REFERENCES customers(id) MATCH FULL;
ALTER TABLE crm_contact ADD CONSTRAINT crm_contactcallerfk FOREIGN KEY(caller) REFERENCES people(id) MATCH FULL;
ALTER TABLE crm_contact ADD CONSTRAINT crm_contactspoke_tofk FOREIGN KEY(spoke_to) REFERENCES people(id) MATCH FULL;
ALTER TABLE crm_contact ADD CONSTRAINT crm_contactsubjfk FOREIGN KEY(subj) REFERENCES comments(id) MATCH FULL;
ALTER TABLE people_email ADD CONSTRAINT people_emailpersonfk FOREIGN KEY(person) REFERENCES people(id) MATCH FULL;
ALTER TABLE cust_contacts ADD CONSTRAINT cust_contactscustomerfk FOREIGN KEY(customer) REFERENCES customers(id) MATCH FULL;
ALTER TABLE vend_contacts ADD CONSTRAINT vend_contactsvendorfk FOREIGN KEY(vendor) REFERENCES vendors(id) MATCH FULL;
ALTER TABLE vend_contacts ADD CONSTRAINT vend_contactspersonfk FOREIGN KEY(person) REFERENCES people(id) MATCH FULL;
ALTER TABLE vendors ADD CONSTRAINT vendorsaddressfk FOREIGN KEY(address) REFERENCES addresses(id) MATCH FULL;
ALTER TABLE gl_periods ADD CONSTRAINT gl_periodsyearfk FOREIGN KEY(year) REFERENCES gl_years(id) MATCH FULL;
ALTER TABLE gl_trans ADD CONSTRAINT gl_transperiodfk FOREIGN KEY(period) REFERENCES gl_periods(id) MATCH FULL;
ALTER TABLE cust_holds ADD CONSTRAINT cust_holdscustomerfk FOREIGN KEY(customer) REFERENCES customers(id) MATCH FULL;
ALTER TABLE cust_holds ADD CONSTRAINT cust_holdsplaced_byfk FOREIGN KEY(placed_by) REFERENCES people(id) MATCH FULL;
ALTER TABLE cust_holds ADD CONSTRAINT cust_holdsapprovalfk FOREIGN KEY(approval) REFERENCES people(id) MATCH FULL;
ALTER TABLE sales_orders ADD CONSTRAINT sales_ordersplaced_byfk FOREIGN KEY(placed_by) REFERENCES people(id) MATCH FULL;
ALTER TABLE purchase_order ADD CONSTRAINT purchase_orderplaced_byfk FOREIGN KEY(placed_by) REFERENCES people(id) MATCH FULL;
ALTER TABLE po_items ADD CONSTRAINT po_itemspo_idfk FOREIGN KEY(po_id) REFERENCES purchase_order(id) MATCH FULL;
ALTER TABLE po_items ADD CONSTRAINT po_itemsitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE purchase_order ADD CONSTRAINT purchase_ordergl_transfk FOREIGN KEY(gl_trans) REFERENCES gl_trans(id) MATCH FULL;
ALTER TABLE sales_orders ADD CONSTRAINT sales_ordersgl_transfk FOREIGN KEY(gl_trans) REFERENCES gl_trans(id) MATCH FULL;
ALTER TABLE cust_phone ADD CONSTRAINT cust_phonecustfk FOREIGN KEY(cust) REFERENCES customers(id) MATCH FULL;
ALTER TABLE cust_fax ADD CONSTRAINT cust_faxcustfk FOREIGN KEY(cust) REFERENCES customers(id) MATCH FULL;
ALTER TABLE people_phone ADD CONSTRAINT people_phonepersonfk FOREIGN KEY(person) REFERENCES people(id) MATCH FULL;
ALTER TABLE people_fax ADD CONSTRAINT people_faxpersonfk FOREIGN KEY(person) REFERENCES people(id) MATCH FULL;
ALTER TABLE vend_fax ADD CONSTRAINT vend_faxvendorfk FOREIGN KEY(vendor) REFERENCES vendors(id) MATCH FULL;
ALTER TABLE vend_phone ADD CONSTRAINT vend_phonevendorfk FOREIGN KEY(vendor) REFERENCES vendors(id) MATCH FULL;
ALTER TABLE vendors ADD CONSTRAINT vendorsprimary_buyerfk FOREIGN KEY(primary_buyer) REFERENCES people(id) MATCH FULL;
ALTER TABLE vendors ADD CONSTRAINT vendorsindustryfk FOREIGN KEY(industry) REFERENCES industries(id) MATCH FULL;
ALTER TABLE vendors ADD CONSTRAINT vendorstermsfk FOREIGN KEY(terms) REFERENCES payment_terms(id) MATCH FULL;
ALTER TABLE vendors ADD CONSTRAINT vendorsgl_acctfk FOREIGN KEY(gl_acct) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE purchase_order ADD CONSTRAINT purchase_ordervendorfk FOREIGN KEY(vendor) REFERENCES vendors(id) MATCH FULL;
ALTER TABLE sales_orders ADD CONSTRAINT sales_orderspay_methodfk FOREIGN KEY(pay_method) REFERENCES pay_types(id) MATCH FULL;
ALTER TABLE cust_pay_typ ADD CONSTRAINT cust_pay_typcustomerfk FOREIGN KEY(customer) REFERENCES customers(id) MATCH FULL;
ALTER TABLE cust_pay_typ ADD CONSTRAINT cust_pay_typpay_typefk FOREIGN KEY(pay_type) REFERENCES pay_types(id) MATCH FULL;
ALTER TABLE inv_attrib ADD CONSTRAINT inv_attribattributefk FOREIGN KEY(attribute) REFERENCES attributes(id) MATCH FULL;
ALTER TABLE inv_attrib_vals ADD CONSTRAINT inv_attrib_valsattribfk FOREIGN KEY(attrib) REFERENCES inv_attrib(id) MATCH FULL;
ALTER TABLE inv_attrib_vals ADD CONSTRAINT inv_attrib_valsvaluefk FOREIGN KEY(value) REFERENCES attrib_vals(id) MATCH FULL;
ALTER TABLE cust_industry ADD CONSTRAINT cust_industrycustomerfk FOREIGN KEY(customer) REFERENCES customers(id) MATCH FULL;
ALTER TABLE cust_industry ADD CONSTRAINT cust_industryindustryfk FOREIGN KEY(industry) REFERENCES industries(id) MATCH FULL;
ALTER TABLE so_item_attrib ADD CONSTRAINT so_item_attribitemfk FOREIGN KEY(item) REFERENCES so_items(id) MATCH FULL;
ALTER TABLE so_item_attrib ADD CONSTRAINT so_item_attribattribfk FOREIGN KEY(attrib) REFERENCES attributes(id) MATCH FULL;
ALTER TABLE so_item_attrib ADD CONSTRAINT so_item_attribattrib_valfk FOREIGN KEY(attrib_val) REFERENCES attrib_vals(id) MATCH FULL;
ALTER TABLE item_recommend ADD CONSTRAINT item_recommenditemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE item_recommend ADD CONSTRAINT item_recommendrecommendfk FOREIGN KEY(recommend) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE cust_addresses ADD CONSTRAINT cust_addressescustomerfk FOREIGN KEY(customer) REFERENCES customers(id) MATCH FULL;
ALTER TABLE cust_addresses ADD CONSTRAINT cust_addressesaddressfk FOREIGN KEY(address) REFERENCES addresses(id) MATCH FULL;
ALTER TABLE user_groups ADD CONSTRAINT user_groupsusrfk FOREIGN KEY(usr) REFERENCES users(id) MATCH FULL;
ALTER TABLE user_groups ADD CONSTRAINT user_groupsgrpfk FOREIGN KEY(grp) REFERENCES groups(id) MATCH FULL;
ALTER TABLE perm_mappings ADD CONSTRAINT perm_mappingsgrpfk FOREIGN KEY(grp) REFERENCES groups(id) MATCH FULL;
ALTER TABLE perm_mappings ADD CONSTRAINT perm_mappingspermfk FOREIGN KEY(perm) REFERENCES permissions(id) MATCH FULL;
ALTER TABLE log_enabled ADD CONSTRAINT log_enabledgrpfk FOREIGN KEY(grp) REFERENCES groups(id) MATCH FULL;
ALTER TABLE log_enabled ADD CONSTRAINT log_enabledlogfk FOREIGN KEY(log) REFERENCES log_ojbs(id) MATCH FULL;
ALTER TABLE logs ADD CONSTRAINT logslogfk FOREIGN KEY(log) REFERENCES log_ojbs(id) MATCH FULL;
ALTER TABLE logs ADD CONSTRAINT logspersonfk FOREIGN KEY(person) REFERENCES people(id) MATCH FULL;
ALTER TABLE gl_period_budget ADD CONSTRAINT gl_period_budgetperiodfk FOREIGN KEY(period) REFERENCES gl_periods(id) MATCH FULL;
ALTER TABLE gl_period_budget ADD CONSTRAINT gl_period_budgetgl_accfk FOREIGN KEY(gl_acc) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE item_cont_mng ADD CONSTRAINT item_cont_mngitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE item_cont_mng ADD CONSTRAINT item_cont_mngcontentfk FOREIGN KEY(content) REFERENCES content_mng(id) MATCH FULL;
ALTER TABLE content_mng ADD CONSTRAINT content_mngmime_typefk FOREIGN KEY(mime_type) REFERENCES mime_types(id) MATCH FULL;
ALTER TABLE inv_categories ADD CONSTRAINT inv_categoriescategoryfk FOREIGN KEY(category) REFERENCES categories(id) MATCH FULL;
ALTER TABLE inventory ADD CONSTRAINT inventoryprimary_catfk FOREIGN KEY(primary_cat) REFERENCES categories(id) MATCH FULL;
ALTER TABLE inv_categories ADD CONSTRAINT inv_categoriesitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE vendor_items ADD CONSTRAINT vendor_itemsattribfk FOREIGN KEY(attrib) REFERENCES attributes(id) MATCH FULL;
ALTER TABLE vendor_items ADD CONSTRAINT vendor_itemsattrib_valfk FOREIGN KEY(attrib_val) REFERENCES attrib_vals(id) MATCH FULL;
ALTER TABLE vend_shipments ADD CONSTRAINT vend_shipmentspurchase_orderfk FOREIGN KEY(purchase_order) REFERENCES purchase_order(id) MATCH FULL;
ALTER TABLE po_items ADD CONSTRAINT po_itemsshippedfk FOREIGN KEY(shipped) REFERENCES vend_shipments(id) MATCH FULL;
ALTER TABLE vendor_buyers ADD CONSTRAINT vendor_buyersvenderfk FOREIGN KEY(vender) REFERENCES vendors(id) MATCH FULL;
ALTER TABLE vendor_buyers ADD CONSTRAINT vendor_buyersbuyerfk FOREIGN KEY(buyer) REFERENCES people(id) MATCH FULL;
ALTER TABLE attrib_disregard ADD CONSTRAINT attrib_disregardattributefk FOREIGN KEY(attribute) REFERENCES inv_attrib(id) MATCH FULL;
ALTER TABLE attrib_disregard ADD CONSTRAINT attrib_disregardattrib_valfk FOREIGN KEY(attrib_val) REFERENCES inv_attrib_vals(id) MATCH FULL;
ALTER TABLE addresses ADD CONSTRAINT addressesterritoryfk FOREIGN KEY(territory) REFERENCES territory(id) MATCH FULL;
ALTER TABLE pay_types ADD CONSTRAINT pay_typescategoryfk FOREIGN KEY(category) REFERENCES pay_category(id) MATCH FULL;
ALTER TABLE gl_period_tot ADD CONSTRAINT gl_period_totgl_accfk FOREIGN KEY(gl_acc) REFERENCES gl_acc(id) MATCH FULL;
ALTER TABLE gl_period_tot ADD CONSTRAINT gl_period_totgl_periodfk FOREIGN KEY(gl_period) REFERENCES gl_periods(id) MATCH FULL;
ALTER TABLE content_mng ADD CONSTRAINT content_mngcategoryfk FOREIGN KEY(category) REFERENCES content_cats(id) MATCH FULL;
ALTER TABLE salesmen_pc ADD CONSTRAINT salesmen_pcsalemanfk FOREIGN KEY(saleman) REFERENCES people(id) MATCH FULL;
ALTER TABLE inv_flags ADD CONSTRAINT inv_flagsitemfk FOREIGN KEY(item) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE inv_flags ADD CONSTRAINT inv_flagsflagfk FOREIGN KEY(flag) REFERENCES flags(id) MATCH FULL;
ALTER TABLE inv_inputs ADD CONSTRAINT inv_inputsitem_idfk FOREIGN KEY(item_id) REFERENCES inventory(id) MATCH FULL;
ALTER TABLE so_item_input ADD CONSTRAINT so_item_inputinputfk FOREIGN KEY(input) REFERENCES inv_inputs(id) MATCH FULL;
ALTER TABLE so_item_input ADD CONSTRAINT so_item_inputsonofk FOREIGN KEY(sono) REFERENCES sales_orders(id) MATCH FULL;
ALTER TABLE addresses ADD CONSTRAINT addressescountryfk FOREIGN KEY(country) REFERENCES countries(id) MATCH FULL;
ALTER TABLE permissions ADD CONSTRAINT permissionsparentfk FOREIGN KEY(parent) REFERENCES permissions(id) MATCH FULL;
ALTER TABLE permissions ADD CONSTRAINT permissionsmodulefk FOREIGN KEY(module) REFERENCES modules(id) MATCH FULL;
