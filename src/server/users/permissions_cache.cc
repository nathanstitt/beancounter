/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * permissions_cache.cc - Mon Apr 22 19:06:08 2002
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

#include "bc-server/users/permissions_cache.h"
#include "bc-server/modules/cache.h"
#include "bc-server/utils/log.h"
#include "bc-server/sql/row_container.h"
#include "bc-server/sql/field.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/user_groups.h"
#include "bc-server/sql/tables/perm_mappings.h"

#include <omnithread.h>
#include <vector>
#include <map>
#include <algorithm>

using namespace USERS;

static permissions_cache* pinstance = 0;

static omni_mutex perms_cache_mutex;
static omni_mutex mod_map_mutex;
static omni_mutex modules_hash_mutex;

permissions_cache*
permissions_cache::instance(){
	perms_cache_mutex.lock();
	if (pinstance == 0){  // is it the first call?
		pinstance = new permissions_cache; // create sole instance
	}
	perms_cache_mutex.unlock();
	return pinstance;
}



permissions_cache::permissions_cache() :
	root_(0)
{
	this->read_perms();
}



// FIXME this is IMHO ugly ass code, but am not
// that worried about it at the present, as it will
// only run on startup
bool
permissions_cache::read_perms(){


	std::vector<perm_st*> v_perms;
	
	SQL::row_container rc;
	{
		SQL::TABLES::permissions::id<> id;
		rc.add_field( id );

		SQL::TABLES::permissions::parent<> parent;
		rc.add_field( parent );

		SQL::TABLES::permissions::code<> code;
		rc.add_field( code );

		SQL::field<UTILS::str_t > str_code;
		str_code.set_select_as( "(select code from modules where id=module)" );
		rc.add_field( str_code );
	}

	SQL::TABLES::permissions table;
	
	SQL::recordset rs( table , rc );

	for ( SQL::recordset::iterator it = rs.begin(); rs.end() != it; it++ ){

		SQL::TABLES::permissions::id<> *id = 
			(*it)->get_field<SQL::TABLES::permissions::id<> >(0);

		SQL::TABLES::permissions::parent<> *parent =
			(*it)->get_field<SQL::TABLES::permissions::parent<> >(1);

		SQL::TABLES::permissions::code<> *code =
			(*it)->get_field<SQL::TABLES::permissions::code<> >(2);

		SQL::field<UTILS::str_t > *str_code =
			(*it)->get_field<SQL::field<UTILS::str_t > >(3);


		assert( id );
		assert( parent );
		assert( code );
		assert( str_code );
		
		permission_i *entry = new permission_i( id->get() );
		entry->_add_ref(); // keep it around until we don't need it
		if ( ! root_ && ( id->get() == parent->get() ) ){
			root_ = new UTILS::tree<permission_i*>(entry);
			entry->set_node( root_ );
			perms_hash_[ id->get() ] = root_;
			// attempt to find module that the perm belongs in
			perms_module_hash_type *hash = this->find_module( str_code->get() );
			if ( hash ) {
				(*hash)[ code->get() ] = root_;
			} else {
				perms_module_hash_type *perm_hash = new perms_module_hash_type;
				(*perm_hash)[ code->get() ] = root_;
				modules_hash_mutex.lock();
				modules_hash_[ str_code->get() ] = perm_hash;
				modules_hash_mutex.unlock();
			}

		} else {
			perm_st *pm = new perm_st;
			pm->id = id->get();
			pm->parent = parent->get();
			pm->i_code = code->get();
			pm->code = str_code->get();
			pm->p = entry;
			v_perms.push_back( pm );
		}

		
		// attempt to find the module in our module hash_map
		// if the module id is not in our module_hash_map, then create and insert it.
		modules_hash_mutex.lock();
		if ( ! modules_hash_.count( str_code->get() ) ){
			modules_hash_[ str_code->get() ] = new perms_module_hash_type;
		}
		modules_hash_mutex.unlock();

	}


	this->map_tree( v_perms );
	this->map_groups();
	return true;
}

void
permissions_cache::map_tree ( std::vector<perm_st*>& v_perms ) {
	// our flag so we don't keep looping forever.
	bool inserted = true;
	// we keep looping until we havn't inserted a perm into the tree, or our temporary perm holder is empty
	while ( inserted && v_perms.size() ) {
		inserted = false;
		// sort out our tree
		// start by looping through each of the permissions we read in from
		// the database
		for (std::vector<perm_st*>::iterator perm=v_perms.begin() ;
		     ( perm != v_perms.end() && ! inserted ); perm++){

			// attempt to find a node in our tree with the id of the current permission's parent
			perms_hash_type::iterator found  = perms_hash_.find( (*perm)->parent );

			// did we find it?
			if ( found != perms_hash_.end() ){

				UTILS::tree<permission_i*> *perm_node = (*found).second->add_child( (*perm)->p );
				(*perm)->p->set_node( perm_node );

				// yes, so add it to our perms_hash_
				perms_hash_[ (*perm)->id ] = perm_node;

				// attempt to find module that the perm belongs in
				perms_module_hash_type *hash = this->find_module( (*perm)->code );

				if ( hash ) { // found it

					// add the perm's location in the tree
					// to the hash_map
					(*hash)[(*perm)->i_code ] = perms_hash_[ (*perm)->id ];
					(*LOG(LOG_DEBUG,"permissions::cache"))  << "Added " << (*perm)->id << "\n";
					// free the perm_st struct
					delete ( (*perm) );
					(*perm) = 0;

					// and erase it from the vector
					v_perms.erase( perm );

					// mark that we did do an insert this loop, so we won't give up yet.
					inserted = true;

				} else { // didn't find it.  Log an error.. mayhap we should abort here?
					(*LOG(LOG_ERR,"permissions::cache")) << "COULD NOT FIND MODULE WITH CODE: " << (*perm)->code << "\n";
				}

			}
		}
	}

	// if we've exited, with perms still in our tree, we need to log the unmapped 'uns
	// as well as free the memory occupied by them.
	if ( v_perms.size() ){
		(*LOG(LOG_ERR,"permissions::cache")) << "COULD NOT MAP ALL DATABASE RECORDS TO TREE!" << "\n";
		for (std::vector<perm_st*>::iterator perm=v_perms.begin() ;
			perm != v_perms.end(); perm++){
			(*LOG(LOG_ERR,"permissions::cache")) << "ID: " << (*perm)->id << " PARENT: " << (*perm)->parent << "\n";

			(*perm)->p->_remove_ref();

			delete ( (*perm) );
			(*perm) = 0;
		}
	}
}


void
permissions_cache::map_groups(){

	// make sure we wern't called twice
	assert ( groups_hash_.empty() );


	SQL::row_container rc;
	{
		SQL::TABLES::perm_mappings::grp<> group;
		rc.add_field( group );
		SQL::TABLES::perm_mappings::perm<> perm;
		rc.add_field( perm );
	}
	SQL::TABLES::perm_mappings table;

	SQL::recordset rs( table , rc );

	for ( SQL::recordset::iterator it = rs.begin(); rs.end() != it; it++ ){
		SQL::TABLES::perm_mappings::grp<> *group = (*it)->get_field<SQL::TABLES::perm_mappings::grp<> >(0);
		SQL::TABLES::perm_mappings::perm<> *perm = (*it)->get_field<SQL::TABLES::perm_mappings::perm<> >(1);

		assert( group );
		assert( perm );

		std::vector<UTILS::tree<permission_i*>* > *v;

		UTILS::tree<permission_i*> *perm_obj =this->find_perm ( perm->get() );

		groups_hash_type::const_iterator it = groups_hash_.find( group->get() );

		if ( it == groups_hash_.end() ){
			if ( perm_obj ) {
				v = new group_perms_type;
				groups_hash_[ group->get() ] = v;
			}
		} else {
			v = (*it).second;
		}

		if ( perm_obj ) {
			v->push_back( perm_obj );
		} else {
			(*LOG(LOG_ERR,"permissions::cache")) << "COULD NOT FIND PERM " << perm->get() << " FOR GROUP " << group->get() << "\n";
		}

	}
}

UTILS::tree<permission_i*>*
permissions_cache::find_perm( int perm ){
	UTILS::tree<permission_i*> *ret_val = 0;

	perms_hash_type::const_iterator it = perms_hash_.find( perm );
	if ( it != perms_hash_.end() ){
		ret_val = (*it).second;
	}
	return ret_val;
}



UTILS::tree<permission_i*>*
permissions_cache::get_perm( const MODULES::mcode& module_code, const PERMS::perm_code& perm_code ){
	UTILS::tree<permission_i*> *ret_val = 0;
	perms_module_hash_type* module = this->find_module( module_code );
	if ( module ) {
		ret_val = this->find_perm( module, perm_code);
	}
	return ret_val;
}

UTILS::tree<permission_i*>*
permissions_cache::find_perm(perms_module_hash_type* module_hash,PERMS::perm_code perm_code ){
	UTILS::tree<permission_i*>* ret_val = 0;
	if (module_hash){
		perms_module_hash_type::const_iterator it = module_hash->find( perm_code );
		
		if ( it != module_hash->end() ){
			ret_val = (*it).second;
		}
	}
	return ret_val;
}

// find all perms hash map that is associated with the given module
permissions_cache::perms_module_hash_type*
permissions_cache::find_module(const std::string& module){
	perms_module_hash_type *ret_val = 0;
	modules_hash_mutex.lock();
        modules_hash_type::const_iterator it = modules_hash_.find( module );
	modules_hash_mutex.unlock();
        if ( it != modules_hash_.end() ){
                ret_val = (*it).second;
        }

	return ret_val;
};

bool
permissions_cache::remove_perm(group_perms_type* group_perms,UTILS::tree<permission_i*>* perm){
	bool ret_val = false;
	if ( perm ){
		group_perms_type::iterator result = std::find(group_perms->begin(), group_perms->end(), perm);
		if ( result != group_perms->end() ){
			group_perms->erase( result );
			ret_val = true;
		}
	}
	return ret_val;
}

bool
permissions_cache::remove_perm( const int group_id, UTILS::tree<permission_i*>* perm ) {
	return this->remove_perm( this->groups_perms( group_id ) ,perm);
}

bool
permissions_cache::remove_perm(const int group_id,const MODULES::mcode& module_code,const PERMS::perm_code& perm_code){
	bool ret_val = false;
	
	UTILS::tree<permission_i*>* perm = this->find_perm( this->find_module( module_code ), perm_code);
	if ( perm ){
		ret_val = this->remove_perm( this->groups_perms( group_id ) ,perm);
	}
	return ret_val;
}


bool
permissions_cache::add_perm_to_group( const int group_id, UTILS::tree<permission_i*>* perm ){
	bool ret_val = false;
	std::cout << __LINE__ << " " << group_id << "\n";
	group_perms_type* group_perms = this->groups_perms( group_id );
	if ( group_perms ){

		std::cout << __LINE__ << "\n";
		
		USERS::group_cache *gcache = USERS::group_cache::instance();
		USERS::group_i *group = gcache->get_group( group_id );

		// make sure we aren't inserting a dup
		if ( ! this->check_perm( group,perm ) ){
			group_perms->push_back( perm );
			ret_val = true;
		}
	}
	return ret_val;
}

permissions_cache::group_perms_type*
permissions_cache::groups_perms( const int group_id ){
	group_perms_type* ret_val = 0;
	groups_hash_type::iterator it = groups_hash_.find( group_id );
	if ( groups_hash_.end() != it ){
		ret_val = (*it).second;
	} else {
		USERS::group_cache *g_cache = USERS::group_cache::instance();
		USERS::group_i* group = g_cache->get_group( group_id );
		if (group){
			ret_val = new group_perms_type;
			groups_hash_[ group_id ] = ret_val;
		}
	}
	return ret_val;
}


UTILS::tree<permission_i*>*
permissions_cache::find_perm( const std::string& module,const PERMS::perm_code& permission ){
	UTILS::tree<permission_i*>* ret_val = 0;

	// first we need to find the hash_table to query for the given module
	perms_module_hash_type *perms_hash = this->find_module(module);

	if ( perms_hash ){
		perms_module_hash_type::iterator it = perms_hash->find( permission );
		if ( perms_hash->end() != it ) {
			ret_val = (*it).second;
		}
	}
	return ret_val;
}

bool
permissions_cache::has_perm( USERS::user_i *user, const std::string& module,const PERMS::perm_code& permission ){
	bool ret_val = 0;
	UTILS::tree<permission_i*>* perm = this->find_perm( module,permission );
	if ( permission ){
		ret_val = this->check_perm( user,perm );
	}
	return ret_val;
}




// check if a the user has the given permission.
// walks through each group the user belongs to calling check_perm(group,perm) for it.
bool
permissions_cache::check_perm( USERS::user_i *user,UTILS::tree<permission_i*> *perm){
	bool ret_val = false;
	
	// get a reference to our groups_cache singleton class
	USERS::group_cache *g_cache = USERS::group_cache::instance();

	// find all the groups the current user holds
	std::list<USERS::group_i*> groups = g_cache->users_groups( user );

	// walk through each group, checking if that group has the permission
 	for ( std::list<USERS::group_i*>::const_iterator group = groups.begin();
		group != groups.end(); group++ ){

		(*LOG(LOG_DEBUG,"permissions::cache")) << "Checking group: " << (*group)->curval()  << "\n";

		ret_val = this->check_perm( (*group),perm );

		// if found there break, as no need to keep looking
		if ( ret_val ){
			break;
		}

	}
	return ret_val;
}

// check if a group has the given permission. walks up the tree for to locate
// a the permission if nessacery.
bool
permissions_cache::check_perm( USERS::group_i *group,UTILS::tree<permission_i*> *perm ){
	bool ret_val = false;

	groups_hash_type::const_iterator it = groups_hash_.find( group->curval() );
	if ( it != groups_hash_.end() ){

		group_perms_type *groups_permissions = (*it).second;
		
		(*LOG(LOG_DEBUG,"permissions::cache")) << "Group: " << group->curval() << " has " << groups_permissions->size() << " Perms\n";
	
		for ( group_perms_type::const_iterator group_perm = groups_permissions->begin();
		      group_perm != groups_permissions->end(); group_perm++ ){

			if ( (*group_perm) == perm || perm->is_parent( (*group_perm) ) ){
				ret_val = true;
				break;
			}
		}
	}
	return ret_val;
}


UTILS::tree<permission_i*>*
permissions_cache::root_perm(){
	(*LOG(LOG_DEBUG,"permissions::cache")) << "Root: " << root_  << "\n";
	return root_;
}
