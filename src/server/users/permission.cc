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
#include "bc-server/users/group_cache.h"
#include "bc-server/sql/tables/perm_mappings.h"
#include "bc-server/sql/row.h"

using namespace users;

permission_i::permission_i( int  id ) :
	rs( sql::tables::permissions() )
{
	this->set_id( id );
}

permission_i::permission_i() :
	id_ ( 0 ),
	savable_i("New User"),
	rs( sql::tables::permissions() )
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

//! unique id number
CORBA::Long 
permission_i::id(){
	return id_;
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

		
users::groups_seq * 
permission_i::groups_having() {
	users::groups_seq *ret_val = new users::groups_seq;
	group_cache *g_cache = group_cache::instance();
	sql::tables::perm_mappings table;
	sql::recordset< utils::tuple< sql::tables::perm_mappings::grp<> > > rs( table );
	rs.exec();
	int i = 0;
	for ( sql::recordset< utils::tuple< sql::tables::perm_mappings::grp<> > >::iterator row = rs.begin(); rs.end() != row; row++ ){
		group_i *grp = g_cache->get_group( (*row)->field<0>()->get() );
		if ( grp ) {
			ret_val->length( i+1 );
			(*ret_val)[i++] = grp->_this();
		}
	}
	return ret_val;
}


CORBA::Boolean
permission_i::add_group(users::group_ptr group) {
	bool ret_val = false;

	sql::tables::perm_mappings table;
	sql::row< utils::tuple< 
		sql::tables::perm_mappings::grp<>,
		sql::tables::perm_mappings::perm<> > > rw(table);
	
	rw.field<0>()->set( group->id() );
	rw.field<1>()->set( id_ );

	if ( rw.write_values() ) {
		permissions_cache *pcache = permissions_cache::instance();
		if (  pcache->add_perm_to_group( group->id(), this ) ) {
			ret_val = this->remove_group_from_children( this,group );
		}
	}
	if ( ! ret_val ) {
		(*LOG(LOG_ERR,"users::permission")) << "failed to add group id: " << group->id() << " to permission id: " << id_ << "\n";
	}
	return ret_val;
}



permissions_seq*
permission_i::child_permissions() {
	permissions_seq *ret_val = new permissions_seq;
  	CORBA::ULong i = 0;
	ret_val->length( this->num_children() );
	for ( utils::tree<permission_i>::iterator it = this->begin(); this->end() != it; it++ ){
		permission_i *perm = dynamic_cast<permission_i*>( (*it) );
		//		permission_i *perm = dynamic_cast<permission_i>( &(*it) );
		if ( perm ) {
			(*ret_val)[ i ] =  perm->_this();
		} else {
			(*LOG(LOG_ERR,"users::permission")) << "AWK! our child is not of the same type that we are ( dynamic_cast failed )\n";
		}

		i++;
	}
	return ret_val;
}

permission_ptr
permission_i::parent() {
	permission_ptr ret_val = users::permission::_nil();
	if ( this->parent() ){
		permission_i *perm = (*it);//dynamic_cast<permission_i*>( this->parent() );
		ret_val = perm->_this();
	}
	return ret_val;
}

users::users_seq *
permission_i::users_having() {
	users::users_seq *ret_val = new users::users_seq;
	return ret_val;
}



bool
permission_i::remove_group_from_children( permission_i *perm,const users::group_ptr& group ){
	bool ret_val = true;
	for ( utils::tree<permission_i>::iterator ci = perm->begin();
	      ( perm->end() != ci) && ret_val;  ci++ ) {

		ret_val = (*ci)->value()->remove_group_from_children( (*ci)->value(), group );
		if ( ret_val )
			ret_val = (*ci)->value()->del_group(group);
	}
}

CORBA::Boolean
permission_i::del_group( users::group_ptr group ) {
	CORBA::Boolean ret_val = false;	
	sql::tables::perm_mappings table;
	sql::row< sql::null_field > rw(table);
	sql::tables::perm_mappings::id<> where;
	where.set( group->id() );
	if  ( rw.remove( where ) ) {
		permissions_cache *pcache = permissions_cache::instance();
		ret_val = pcache->remove_perm( group->id(),this );
	}
	if ( ! ret_val ) {
		(*LOG(LOG_ERR,"users::permission")) << "failed to remove group id: " << group->id() << " from permission id: " << id_ << "\n";
	}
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

	permissions_cache *pcache = permissions_cache::instance();

	permission_i* parent_perm = pcache->get_perm( parent->id() );

	if ( parent_perm ){
		sql::tables::permissions table;

		sql::row< utils::tuple< sql::tables::permissions::parent<> > > rw(table);
		sql::tables::permissions::id<> where;

		rw.field<0>()->set( parent->id() );
		where.set( id_ );
		if ( rw.write_values() ) {
			ret_val = node_->reparent( parent_perm->node() );
		}
	}

	if ( ! ret_val ) {
		(*LOG(LOG_ERR,"users::permission"))  << "Failed to retrieve permission object for perm id: "
						     << parent->id()
						     << " from perm cache\n";
	}


	return ret_val;
}


