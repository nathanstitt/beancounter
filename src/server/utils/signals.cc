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

#include "bc-server/utils/signals.h"
#include "bc-server/users/groups_cache.h"
#include "bc-server/users/permissions_cache.h"
#include "bc-server/utils/log.h"
#include "bc-server/modules/cache.h"
#include "bc-server/sql/rdms.h"
#include "bc-server/utils/xml/init.h"

#include "bc-server/utils/config_file.h"

#include "bc-corba/beancounter.h"

#include "omnithread.h"
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <unistd.h>
#include <stdio.h>



static std::list<utils::callback*> call_backs;
static omni_mutex call_back_mutex;
static CORBA::ORB_var *orb;

bool init_shutdown_thread();
static utils::xml::init xmlinit;
void
utils::register_callback( const ::utils::callback& call ){
 	omni_mutex_lock l( call_back_mutex );
 	call_backs.push_back( call.clone() );
 	if ( logging_is_enabled() ) {
		(*LOG(LOG_NOTICE,"prog_ctrl")) << "added callback for " << call.name() << std::endl;
	}
}

bool
utils::initialize_objects::operator()(){

	bool ret_val = true;

	ret_val = utils::config_file::initialize();

	if ( ret_val ) {
		ret_val = utils::log_control::initialize();
	} else {
		std::cout << "unable to initialize config file" << std::endl;
	}

	if ( ret_val ) {
		ret_val = sql::rdms::initialize();
	} else {
		std::cout << "unable to initialize logging" << std::endl;
	
	}

	if ( ret_val ) {
		ret_val = modules::cache::initialize();
	
	} else {
		(*LOG(LOG_ERR,"prog_ctrl")) << "rdms failed to initialize" << std::endl;
	}

	if ( ret_val ) {
		ret_val = users::groups_cache::initialize();
	} else {
		(*LOG(LOG_ERR,"prog_ctrl")) << "modules cache failed to initialize" << std::endl;
	}


	if ( ret_val ) {
		ret_val = users::permissions_cache::initialize();
	} else {
		(*LOG(LOG_ERR,"prog_ctrl")) << "group cache failed to initialize" << std::endl;
	}

	if ( ! ret_val ) {
		(*LOG(LOG_ERR,"prog_ctrl")) << "permissions cache failed to initialize" << std::endl;
	}


	return ret_val;
};

bool
utils::callback::startup(){
	return true;
	
}

bool
utils::callback::shutdown(){
	return true;
}

bool
utils::callback::hup(){
	return true;
};



bool
utils::startup( CORBA::ORB_var &orb_cp ){
	orb = &orb_cp;
	bool ret_val = true;
	ret_val = init_shutdown_thread();
	for ( std::list<callback*>::iterator it = call_backs.begin(); ret_val && ( call_backs.end() != it); it++ ){
		(*LOG(LOG_NOTICE,"prog_ctrl")) << " about to call startup handler for " << (*it)->name() << std::endl;
		if ( ! (*it)->startup() ){
			(*LOG(LOG_ERR,"prog_ctrl")) << (*it)->name() << " failed to initialize" << std::endl;
			ret_val = false;
		}
	}
	
	return ret_val;	
};

bool
utils::hup(){
	bool ret_val = true;
	for ( std::list<callback*>::iterator it = call_backs.begin(); ret_val && ( call_backs.end() != it); it++ ){
		(*LOG(LOG_NOTICE,"prog_ctrl")) << " about to call HUP handler for " << (*it)->name() << std::endl;
		if ( ! (*it)->hup() ){
			(*LOG(LOG_ERR,"prog_ctrl")) << (*it)->name() << " failed HUP" << std::endl;
			ret_val = false;
		}
	}
	return ret_val;
};

bool
utils::shutdown(){
	bool ret_val = true;
	for ( std::list<callback*>::reverse_iterator it = call_backs.rbegin(); ret_val && ( call_backs.rend() != it); it++ ){
		if ( logging_is_enabled() ) {
			(*LOG(LOG_NOTICE,"prog_ctrl")) << " about to call shutdown handler for " << (*it)->name() << std::endl;
		}
		if ( ! (*it)->shutdown() ){
			if ( logging_is_enabled() ) {
				(*LOG(LOG_ERR,"prog_ctrl")) << (*it)->name() << " failed to shutdown" << std::endl;
			}
			ret_val = false;
		}
		delete *it;
	}

	return ret_val;
};






extern "C" {
	extern sem_t signal_sem;
	extern sem_t hup_sem;
	extern sem_t finalize_sem;
	extern void *handler_(void *);
	extern void handler(int);
};

sem_t signal_sem;
sem_t hup_sem;
sem_t finalize_sem;
extern 

void *handler_(void *_)
{
	for (;;) {
		sem_wait(&signal_sem);
		// do whatever we need to do on SIGHUP (reconfigure, etc.)
		if (!sem_trywait(&hup_sem)) {
			utils::hup(); 
		}
		// catch SIGINT/SIGTERM
		if (!sem_trywait(&finalize_sem)) {
			(*LOG(LOG_NOTICE,"prog_ctrl")) << "shuttting down" << std::endl;
			(*orb)->shutdown( false ); // causes the_orb->run() to return
			utils::shutdown();
			return(0); // complete this thread
		}
	}
}

// the signal handler
void
handler(int s) {
	if (s == SIGHUP) {
		sem_post(&hup_sem);
	} else {
		sem_post(&finalize_sem);
	}
	sem_post(&signal_sem);
}


bool
init_shutdown_thread(){
	sem_init(&signal_sem, 0, 0);
	sem_init(&hup_sem, 0, 0);
	sem_init(&finalize_sem, 0, 0);
	{
		pthread_t shutdown_thread;
		pthread_create(&shutdown_thread, 0, handler_, 0);
	}

	{
		struct sigaction action;
		
		action.sa_handler = handler;
		sigemptyset(&action.sa_mask);
		action.sa_flags = 0;

		sigaction(SIGHUP, &action, 0);
		sigaction(SIGINT, &action, 0);
		sigaction(SIGTERM, &action, 0);
	}
	return true;
}


