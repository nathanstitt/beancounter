/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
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


#include "bc-server/types/ref_counted.h"
#include "bc-server/utils/log.h"
#include "bc-server/types/base.h"

extern PortableServer::POA_var poa;

using namespace TYPES;

ref_counted_i::ref_counted_i() :
	count_ ( 0 )	
{
	(*LOG(LOG_DEBUG,"memory")) << this << " called into the world to serve" << std::endl;
}


void
ref_counted_i::_add_ref(){
	count_mutex_.lock();
	count_++;
	count_mutex_.unlock();
}


void
ref_counted_i::_remove_ref(){
	count_mutex_.lock();
	bool done = ( --count_ > 0 );
	count_mutex_.unlock();

	if( done )  return;

	if( count_ < 0 ) {
		(*LOG(LOG_ERR,"memory")) << this << " GREAT JUMPING JOLLY! I have an impossible negative ref count!" << std::endl;
		return;
	}
	//	PortableServer::ObjectId_var oid = poa->servant_to_id(this);
	//	if ( ! CORBA::is_nil( oid ) ) {
	//poa->deactivate_object(oid);
	
	delete this;
}

void
ref_counted_i::destroy(){

	(*LOG(LOG_DEBUG,"memory")) << this << " destroy called" << std::endl;
	PortableServer::ObjectId_var oid = poa->servant_to_id(this);
	poa->deactivate_object(oid);
}



ref_counted_i::~ref_counted_i(){
	base_i *me = dynamic_cast<base_i*>(this);
	if ( me ) {
		(*LOG(LOG_DEBUG,"memory")) << this << " deleted - label : " << me->label() << std::endl;
	} else {
		(*LOG(LOG_DEBUG,"memory")) << this << " deleted" << std::endl;
	}
}
