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
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/field.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/user_groups.h"
#include "bc-server/sql/tables/perm_mappings.h"

#include <omnithread.h>
#include <vector>
#include <map>
#include <algorithm>

using namespace users;

static permissions_cache* pinstance = 0;


static omni_mutex modules_hash_mutex;

permissions_cache*
permissions_cache::instance(){
	return pinstance;
}



permissions_cache::permissions_cache() :
	root_(0)
{
	this->read_perms();
}


bool
permissions_cache::initialize(){
	if (pinstance == 0){  // is it the first call?
                pinstance = new permissions_cache; // create sole instance
		callback cb;
		::utils::register_callback( cb );
		return true;
        } else {
		return false;
	}
}


bool
permissions_cache::callback::shutdown() {
	delete pinstance;
	pinstance = 0;
	return true;
};

permissions_cache::callback*
permissions_cache::callback::clone() const {
	return new callback;
}

std::string
permissions_cache::callback::name() const {
	return "permissions cache";
}




// FIXME this is IMHO ugly ass code, but am not
// that worried about it at the present, as it will
// only run on startup
bool
permissions_cache::read_perms(){


	std::vector<perm_st*> v_perms;
	typedef utils::tuple<
		sql::tables::permissions::id<>,
		sql::tables::permissions::parent<>,
		sql::tables::permissions::code<>,
		sql::field<utils::str_t > > tuple_type;


	sql::tables::permissions table;
	sql::recordset< tuple_type > rs( table );
	
	rs.field<3>()->set_select_as( "(select code from modules where id=module)" );

	rs.exec();
	for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){
		sql::tables::permissions::id<> *id = (*row)->field<0>();
		sql::tables::permissions::parent<> *parent = (*row)->field<1>();
		sql::tables::permissions::code<> *code = (*row)->field<2>();
		sql::field<utils::str_t > *str_code = (*row)->field<3>();

		assert( id );
		assert( parent );
		assert( code );
		assert( str_code );
		
		permission_i *entry = new permission_i( id->get() );
		entry->_add_ref(); // keep it around until we don't need it
		if ( ! root_ && ( id->get() == parent->get() ) ){
			root_ = new utils::tree<permission_i*>(entry);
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

				utils::tree<permission_i*> *perm_node = (*found).second->add_child( (*perm)->p );
				(*perm)->p->set_node( perm_node );

				// yes, so add it to our perms_hash_
				perms_hash_[ (*perm)->id ] = perm_node;

				// attempt to find module that the perm belongs in
				perms_module_hash_type *hash = this->find_module( (*perm)->code );

				if ( hash ) { // found it

					// add the perm's location in the tree
					// to the hash_map
					(*hash)[(*perm)->i_code ] = perms_hash_[ (*perm)->id ];
					(*LOG(LOG_DEBUG,"perm_cache"))  << "Added " << (*perm)->id << "\n";
					// free the perm_st struct
					delete ( (*perm) );
					(*perm) = 0;

					// and erase it from the vector
					v_perms.erase( perm );

					// mark that we did do an insert this loop, so we won't give up yet.
					inserted = true;

				} else { // didn't find it.  Log an error.. mayhap we should abort here?
					(*LOG(LOG_ERR,"perm_cache")) << "COULD NOT FIND MODULE WITH CODE: " << (*perm)->code << "\n";
				}

			}
		}
	}

	// if we've exited, with perms still in our tree, we need to log the unmapped 'uns
	// as well as free the memory occupied by them.
	if ( v_perms.size() ){
		(*LOG(LOG_ERR,"perm_cache")) << "COULD NOT MAP ALL DATABASE RECORDS TO TREE!" << "\n";
		for (std::vector<perm_st*>::iterator perm=v_perms.begin() ;
			perm != v_perms.end(); perm++){
			(*LOG(LOG_ERR,"perm_cache")) << "ID: " << (*perm)->id << " PARENT: " << (*perm)->parent << "\n";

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

	typedef utils::tuple<
		sql::tables::perm_mappings::grp<>,
		sql::tables::perm_mappings::perm<> > tuple_type;

	sql::tables::perm_mappings table;
	sql::recordset< tuple_type > rs( table );
	rs.exec();
	for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){

		sql::tables::perm_mappings::grp<> *group = (*row)->field<0>();
		sql::tables::perm_mappings::perm<> *perm = (*row)->field<1>();

		assert( group );
		assert( perm );

		std::vector<utils::tree<permission_i*>* > *v;

		utils::tree<permission_i*> *perm_obj =this->find_perm ( perm->get() );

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
			(*LOG(LOG_ERR,"perm_cache")) << "COULD NOT FIND PERM " << perm->get() << " FOR GROUP " << group->get() << "\n";
		}

	}
}

utils::tree<permission_i*>*
permissions_cache::get_perm( int perm_id ) {
	return this->find_perm( perm_id );
}


utils::tree<permission_i*>*
permissions_cache::get_perm( const modules::mcode& module_code, const perms::perm_code& perm_code ){
	utils::tree<permission_i*> *ret_val = 0;
	perms_module_hash_type* module = this->find_module( module_code );
	if ( module ) {
		ret_val = this->find_perm( module, perm_code);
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
permissions_cache::remove_perm(group_perms_type* group_perms,utils::tree<permission_i*>* perm){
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
permissions_cache::remove_perm( const int group_id, utils::tree<permission_i*>* perm ) {
	return this->remove_perm( this->groups_perms( group_id ) ,perm);
}

bool
permissions_cache::remove_perm(const int group_id,const modules::mcode& module_code,const perms::perm_code& perm_code){
	bool ret_val = false;
	
	utils::tree<permission_i*>* perm = this->find_perm( this->find_module( module_code ), perm_code);
	if ( perm ){
		ret_val = this->remove_perm( this->groups_perms( group_id ) ,perm);
	}
	return ret_val;
}


bool
permissions_cache::add_perm_to_group( const int group_id, utils::tree<permission_i*>* perm ){
	bool ret_val = false;
	std::cout << __LINE__ << " " << group_id << "\n";
	group_perms_type* group_perms = this->groups_perms( group_id );
	if ( group_perms ){

		std::cout << __LINE__ << "\n";
		
		users::group_cache *gcache = users::group_cache::instance();
		users::group_i *group = gcache->get_group( group_id );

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
		users::group_cache *g_cache = users::group_cache::instance();
		users::group_i* group = g_cache->get_group( group_id );
		if (group){
			ret_val = new group_perms_type;
			groups_hash_[ group_id ] = ret_val;
		}
	}
	return ret_val;
}

utils::tree<permission_i*>*
permissions_cache::find_perm( const std::string& module,const perms::perm_code& permission ){
	utils::tree<permission_i*>* ret_val = 0;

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

utils::tree<permission_i*>*
permissions_cache::find_perm(perms_module_hash_type* module_hash,perms::perm_code perm_code ){
	utils::tree<permission_i*>* ret_val = 0;
	if (module_hash){
		perms_module_hash_type::const_iterator it = module_hash->find( perm_code );
		
		if ( it != module_hash->end() ){
			ret_val = (*it).second;
		}
	}
	return ret_val;
}

utils::tree<permission_i*>*
permissions_cache::find_perm( int perm ){
	utils::tree<permission_i*> *ret_val = 0;

	perms_hash_type::const_iterator it = perms_hash_.find( perm );
	if ( it != perms_hash_.end() ){
		ret_val = (*it).second;
	}
	return ret_val;
}


bool
permissions_cache::has_perm( users::user_i *user, const std::string& module,const perms::perm_code& permission ){
	bool ret_val = 0;
	utils::tree<permission_i*>* perm = this->find_perm( module,permission );
	if ( permission ){
		ret_val = this->check_perm( user,perm );
	}
	return ret_val;
}




// check if a the user has the given permission.
// walks through each group the user belongs to calling check_perm(group,perm) for it.
bool
permissions_cache::check_perm( users::user_i *user,utils::tree<permission_i*> *perm){
	bool ret_val = false;
	
	// get a reference to our groups_cache singleton class
	users::group_cache *g_cache = users::group_cache::instance();

	// find all the groups the current user holds
	std::list<users::group_i*> groups = g_cache->users_groups( user );

	// walk through each group, checking if that group has the permission
 	for ( std::list<users::group_i*>::const_iterator group = groups.begin();
		group != groups.end(); group++ ){

		(*LOG(LOG_DEBUG,"perm_cache")) << "Checking group: " << (*group)->curval()  << "\n";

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
permissions_cache::check_perm( users::group_i *group,utils::tree<permission_i*> *perm ){
	bool ret_val = false;

	groups_hash_type::const_iterator it = groups_hash_.find( group->curval() );
	if ( it != groups_hash_.end() ){

		group_perms_type *groups_permissions = (*it).second;
		
		(*LOG(LOG_DEBUG,"perm_cache")) << "Group: " << group->curval() << " has " << groups_permissions->size() << " Perms\n";
	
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


utils::tree<permission_i*>*
permissions_cache::root_perm(){
	(*LOG(LOG_DEBUG,"perm_cache")) << "Root: " << root_  << "\n";
	return root_;
}
