/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "bc-server/users/permission.h"

using namespace users;

permission_i::permission_i( int  id ) :
	rs( sql::tables::permissions() ),
	node_( 0 )
{
	this->set_id( id );
}


permission_i::permission_i() :
	id_ ( 0 ),
	savable_i("New User"),
	rs( sql::tables::permissions() ),
	node_( 0 )
{
	rs.add_row();
	this->read_values();
	row->set_sequence(sequence_);
}


void
permission_i::set_id(int value){
	id_ = value;
	where_.set( id_ );
	rs.exec( &where_ );
	this->read_values();
	std::string label("Permission ");
	label += name_->string_get();
	this->set_label( label );
}

void
permission_i::read_values(){
	if ( ! rs.empty() ){
		row = * ( rs.begin() );
		code_ 	      = row->field<0>();
		name_ 	      = row->field<1>();
		description_  = row->field<2>();
	} else {
		(*LOG(LOG_ERR,"users::permission_i")) << "Failed to read values" << std::endl;
	}

}



CORBA::Boolean
permission_i::sync(){
	if ( id_ ) {
		where_.set( id_ );
		row->set_where( where_ );
	}
	bool ret_val =  row->write_values();
	if ( ! id_ ){
 		id_ = sequence_.get();
 	}
 	return ret_val;
}

types::string_obj_ptr
permission_i::name(){
	types::string_obj_i *ret_val = new types::string_obj_i;
	name_->observe( ret_val );
	return ret_val->_this();
}

types::string_obj_ptr
permission_i::description(){
	types::string_obj_i *ret_val = new types::string_obj_i;
	description_->observe( ret_val );
	return ret_val->_this();
}

modules::entry_ptr
permission_i::module_defining(){
	return  modules::entry::_nil();
};


perms::perm_code
permission_i::perm_code(){
	return  code_->get();
}


utils::tree<permission_i*>*
permission_i::get_node(){
	return node_;
}


bool
permission_i::set_node( utils::tree<permission_i*> *node ){
	node_=node;
	return true;
}


		
users::groups_seq * 
permission_i::groups_having() {
	users::groups_seq *ret_val = new users::groups_seq;

// 	std::string sqlstmt("select grp from perm_mappings where perm=");
// 	// aquire a database handle
// 	sql::sql *handle = ::sql::sql::handle();

// 	users::group_cache *gcache = ::users::group_cache::instance();

// 	sql::recordset rs=handle->select(sqlstmt+id_);
// 	// loop through results
// 	CORBA::ULong i = 0;
// 	while ( !rs.eof() ){
// 		sql::row row=rs.currow();
// 		users::group_i *group = gcache->get_group( row.as_int(0) );
// 		if ( group ){
// 			ret_val->length( i+1 );
// 			(*ret_val)[i] = group->_this();
// 			i++;
// 		}
// 		rs.next();
// 	}
// 	handle->release();
	return ret_val;
}

permissions_seq*
permission_i::child_permissions() {
	permissions_seq *ret_val = new permissions_seq;
//  	CORBA::ULong i = 0;
//  	if ( node_){
//  		ret_val->length( node_->num_children() );
//  		for ( utils::tree<permission_i*>::child_iterator it = node_->first_child(); it != node_->last_child(); it++ ) {  
// 			try {
// 				(*ret_val)[ i ] =  (*it)->value()->_this();
// 			}
// 			catch ( CORBA::BAD_PARAM ){
// 				std::cerr << "Caught!\n";
// 			}
//  			i++;
//  		}
//  	}
	return ret_val;
}

permission_ptr
permission_i::parent() {
 	if ( node_){
		if ( node_->is_root() ) {
			return users::permission::_nil();
		} else {
			return node_->parent()->value()->_this();
		}
 	} else {
		return users::permission::_nil();
	}
	return users::permission::_nil();
}

users::users_seq *
permission_i::users_having() {
	users::users_seq *ret_val = new users::users_seq;
	return ret_val;
}


CORBA::Boolean
permission_i::add_group(users::group_ptr group) {
	bool ret_val = false;
// 	std::cout << "attempting to add group: " << group->name()->get() << "\n";

// 	cache *pcache = cache::instance();

// 	if ( pcache->add_perm_to_group( group->id(),node_ ) ){
// 		std::string sqlstmt("insert into perm_mappings (grp,perm) values (");
// 		sqlstmt += this->int_to_string( group->id() ) + "," + id_ + ")";
// 		sql::sql *handle = sql::sql::handle();
// 		if ( handle->exec( sqlstmt ) ) {
// 			ret_val = true;
// 		}
// 		handle->release();
// 		if ( ret_val ){
// 			this->remove_group_from_children( this,group );
// 		}
		
// 	}
	
	return ret_val;
}

void
permission_i::remove_group_from_children( permission_i *perm,const users::group_ptr& group ){
// 	for ( utils::tree<permission_i*>::child_iterator ci = perm->node_->first_child(); perm->node_->last_child() != ci; ci++ ){
// 		(*ci)->value()->remove_group_from_children( (*ci)->value(), group );
// 		(*ci)->value()->del_group(group);
// 	}
}

CORBA::Boolean
permission_i::del_group( users::group_ptr group ) {
	CORBA::Boolean ret_val = false;	
// 	cache *pcache = cache::instance();
// 	if (  pcache->remove_perm( group->id(),node_) ) {

// 		std::string sqlstmt("delete from perm_mappings where grp = ");
// 		sqlstmt += this->int_to_string( group->id() ) + " and perm = " + id_;

// 		sql::sql *handle = ::sql::sql::handle();
// 		ret_val = handle->exec(sqlstmt);
// 		handle->release();
// 	}
	return ret_val;
}


int
permission_i::curval(){
	return id_;
}


int
permission_i::operator=( int value ){

	this->set_id( value );
	return value;
}




CORBA::Boolean
permission_i::reparent( permission_ptr parent ){
	bool ret_val = false;
// 	cache *pcache = cache::instance();

// 	utils::tree<permission_i*>* parent_perm = pcache->get_perm( parent->module_defining()->code(), parent->perm_code() );

// 	if ( parent_perm ){
// 		sql::tables::permissions ptable;
// 		std::stringstream sqlstmt;
// 		sqlstmt << "update " << ptable << " set " <<  ptable.parent().field_name() << " = " << parent_perm->value()->id() << " where id = " << id_;
// 		sql::sql *handle = sql::sql::handle();
// 		if ( handle->exec( sqlstmt.str() ) ) {
// 			if ( node_->reparent( parent_perm ) ) {
// 				ret_val = true;
// 			} else {
// 				LOG(LOG_ERR,__FILE__) << LOCATION << "Failed to reparent in memory tree module: "
// 						      << parent->module_defining()->code()
// 						      << " ID: " << parent_perm->value()->id() << std::endl;
// 			}
// 		} else {
// 			LOG(LOG_ERR,__FILE__) << LOCATION << "sql statement: " << sqlstmt.str() << " Failed" << std::endl;
// 		}
		
// 	} else {
// 		LOG(LOG_ERR,__FILE__) << LOCATION << "Failed to retrieve MODULE: "
// 				      << parent->module_defining()->code()
// 				      << " ID: " << parent_perm->value()->id()
// 				      << " from perm cache\n";
// 	}
// 	LOG(LOG_ERR,__FILE__) << LOCATION << "Reparent returning: " << ret_val << std::endl;
	return ret_val;
}


