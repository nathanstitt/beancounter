/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * $Id$
 * server.cc - Sat Nov 10 21:28:40 2001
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


#include <iostream>
#include <fstream>

#include "config.h"
#include "bc-corba/beancounter.h"

#include "bc-server/modules/entries.h"
#include "bc-server/utils/log.h"
#include "bc-server/users/login.h"
#include "bc-server/utils/user_cookie.h"

#include <dlfcn.h>
#include <omnithread.h>

#include "bc-server/utils/crypt_pass.h"
#include "bc-server/utils/signals.h"
#include "bc-server/users/user.h"
#include "bc-server/utils/config_ptr.h"
#include <map>
static CORBA::ORB_var orb;
PortableServer::POA_var poa;
PortableServer::POAManager_var pman;

bool init_corba(int argc, char **argv);

bool load_modules();

int main(int argc, char **argv)
{
	bool status = true;
	utils::initialize_objects iop;

	if ( iop() ) {
		(*LOG(LOG_NOTICE,"server")) << "objects notified cleanly" << std::endl;
		std::string crypted = utils::crypt::encrypt( "test" );

		utils::config_ptr config;

// 		std::map<const char*,const char*> dbconf;

// 		utils::xml::node &root = config->get_root_node();
// 		std::cout << "root node is '" << root.get_name() << "'\n";

// 		utils::xml::node::const_iterator child(root.begin()), child_end(root.end());

// 		for (; child != child_end; ++child) {
// 			if (child->is_text()) continue;
// 			std::cout << "child node '" << child->get_name() << "'\n";
		
// 			utils::xml::node::const_iterator ch( (*child).begin()), child_end((*child).end());
// 			for (; ch != child_end; ++ch) {
// 				if (ch->is_text()) continue;
// 				dbconf[ ch->get_name() ] = ch->get_content();
// 				std::cout << "       child node '" << ch->get_name() << "'\n";
// 			}
// 			std::map<const char*,const char*>::iterator it;
// 			for ( it = dbconf.begin(); it != dbconf.end(); it++ ){
// 				std::cout << "                   " << (*it).first << " = " << (*it).second << std::endl;
// 			}
// 			dbconf.clear();
// 		}

		

		if ( utils::startup(orb) ){
			(*LOG(LOG_NOTICE,"server")) << "objects started cleanly" << std::endl;
			(*LOG(LOG_NOTICE,"server")) << "now starting corba services" << std::endl;
			init_corba( argc,argv );
		} else {
			(*LOG(LOG_NOTICE,"server")) << "objects did not start cleanly" << std::endl;
		}
	} else {
		(*LOG(LOG_NOTICE,"server")) << "objects failed notification" << std::endl;
	}

	
// 	(*LOG(LOG_NOTICE,"server")) << "shutdown cleanly" << std::endl;

 
// 	std::cout << "crypt: " << crypted << " compares " << utils::crypt::compare("test",crypted) << std::endl;


// 	if ( init_logging() &&  init_shutdown_thread() ) {

// 		(*LOG(LOG_NOTICE,"server")) << "begining operation - starting corba" << std::endl;
// 		init_corba( argc,argv );
// 		(*LOG(LOG_NOTICE,"server")) << "shutdown cleanly" << std::endl;
// 	} else {
// 		(*LOG(LOG_NOTICE,"server")) << "failed to start server" << std::endl;
// 	}



	return ! status;

	
}

std::string mem_use ();


void cleanup (int sig);

static CosNaming::NamingContext_ptr get_context(CORBA::ORB_var orb);

CORBA::Boolean bind_object( CosNaming::NamingContext_ptr context,CORBA::Object_ptr objref, CosNaming::Name& objectName );





typedef void 
( *dynamic_module_func_type )
	( CosNaming::NamingContext_ptr context,PortableServer::POA_var poa );


bool
load_modules(){

		//		CORBA::String_var sior(orb->object_to_string(obj));

		//		std::cerr << "'" << (char*)sior << "'" << std::endl;


// 		dynamic_module_func_type dnamic_module_func = 0;

// 		std::cerr << "Starting Modules Load\n";
// 		/* Load dynamically loaded library */
// 		void *lib_handle = dlopen("/home/nas/code/build/src/server/modules/core/.libs/libbccore.so", RTLD_NOW|RTLD_GLOBAL);
// 		if (! lib_handle ) {
// 			std::cerr << "Couldn't open lib: " <<  dlerror() << std::endl;
// 			exit(1);
// 		}
// 		if ( ( dnamic_module_func = ( dynamic_module_func_type ) dlsym( lib_handle, "initilize" ) ) == NULL ) {
// 			std::string err( dlerror() );
// 			std::cerr << err << "\n";
// 		} else {
// 			dnamic_module_func( our_context,poa );
// 		}
// 		std::cerr << "Finished Modules Load\n";

		// now that modules have all registered themselves, read perms into cache


		
		//	login->_remove_ref();


	return true;
}

omni_thread::key_t cookie_key;

bool init_corba(int argc, char **argv){

	try {
		orb = CORBA::ORB_init(argc, argv, "omniORB4");


		CORBA::Object_var obj = orb->resolve_initial_references("RootPOA");

		poa = PortableServer::POA::_narrow(obj);
		
		CosNaming::NamingContext_var our_context = get_context(orb);
		
		if ( CORBA::is_nil( our_context ) ) {
			std::cerr << "Unable to bind our context\n";
			return 1;
		}

		cookie_key = omni_thread::allocate_key();
		omniORB::getInterceptors()->serverReceiveRequest.add(&cookie_interceptor);

		users::login_i *login = new users::login_i;
		login->_add_ref();
		PortableServer::ObjectId_var login_id = poa->activate_object( login );
		obj = login->_this();

		CosNaming::Name obj_name;
		obj_name.length(1);
		obj_name[0].id   = (const char*) "Login";       // string copied
		obj_name[0].kind = (const char*) "bc-obj";      // string copied

		if (! bind_object( our_context,obj,obj_name) ) {
			std::cerr << "Unable to bind login object\n";
			return 1;
		}
	
		modules::entries_i *entries = new modules::entries_i;
		entries->_add_ref();
		PortableServer::ObjectId_var entries_id = poa->activate_object( entries );
		obj = entries->_this();

		obj_name[0].id   = (const char*) "ModuleEntries";       // string copied
		obj_name[0].kind = (const char*) "bc-obj";              // string copied

		if (! bind_object( our_context,obj,obj_name) ) {
			std::cerr << "Unable to bind module entries object\n";
			return 1;
		}
		
		pman = poa->the_POAManager();
		pman->activate();

		orb->run();

		delete entries;
		delete login;

	}
	catch(CORBA::SystemException&) {
		std::cerr << "Caught CORBA::SystemException.\n"
			  << "Are you sure the Nameing Service is running and specified correctly in "
			  << CONFIG_FILE << " ?\n";
		
	}
	catch(CORBA::Exception& e) {
		std::cerr << "Caught CORBA::Exception.\n" ;
		
	}
	catch(omniORB::fatalException& fe) {
		std::cerr << "Caught omniORB::fatalException:" << std::endl;
		std::cerr << "  file: " << fe.file() << std::endl;
		std::cerr << "  line: " << fe.line() << std::endl;
		std::cerr << "  mesg: " << fe.errmsg() << std::endl;
	}
	catch(...) {
		std::cerr << "Caught unknown exception." << std::endl;
	}

	orb->destroy();

 	return 0;
}

//////////////////////////////////////////////////////////////////////





static CosNaming::NamingContext_ptr
get_context(CORBA::ORB_var orb) {
	
	CosNaming::NamingContext_ptr ret_val;
	CosNaming::NamingContext_ptr rootContext;

	try {
		// Obtain a reference to the root context of the Name service:
		CORBA::Object_var obj;

		obj = orb->resolve_initial_references("NameService");

		// Narrow the reference returned.
		rootContext = CosNaming::NamingContext::_narrow(obj);
	
		
		if( CORBA::is_nil(rootContext) ) {
			std::cerr << "Failed to narrow the root naming context." << std::endl;
			return 0;
		}
	}

	catch(CORBA::ORB::InvalidName& ex) {
		// This should not happen!
		std::cerr << "Service required is invalid [does not exist]." << std::endl;
		return 0;
	}

	try {
		// Bind our context  to the root context:
		CosNaming::Name context_name;
		context_name.length(1);
		context_name[0].id   = (const char*) PACKAGE;       // string copied
		context_name[0].kind = (const char*) "bc-app"; // string copied

		try {
			// Bind the context to root.
			ret_val = rootContext->bind_new_context(context_name);
		}
		catch(CosNaming::NamingContext::AlreadyBound& ex) {
			// If the context already exists, this exception will be raised.
			// In this case, just resolve the name and assign our return value
			// to the object returned:

			CORBA::Object_var obj;
			obj = rootContext->resolve(context_name);
			ret_val = CosNaming::NamingContext::_narrow(obj);
			if( CORBA::is_nil( ret_val ) ) {
				std::cerr << "Failed to narrow naming context." << std::endl;
				return 0;
			}
		}
	}
	catch(CORBA::COMM_FAILURE& ex) {
		std::cerr << "Caught system exception COMM_FAILURE -- unable to contact the "
		     << "naming service." << std::endl;
		return 0;
	}
	catch(CORBA::SystemException&) {
		std::cerr << "Caught a CORBA::SystemException while using the naming service."
		     << std::endl;
		return 0;
	}

	return ret_val;
}

CORBA::Boolean
bind_object( CosNaming::NamingContext_ptr context,CORBA::Object_ptr objref, CosNaming::Name& object_name ) {

	try {
		context->bind(object_name, objref);
	}
	catch(CosNaming::NamingContext::AlreadyBound& ex) {
		context->rebind(object_name, objref);
	}
	// Note: Using rebind() will overwrite any Object previously bound
	//       Alternatively, bind() can be used, which will raise a
	//       CosNaming::NamingContext::AlreadyBound exception if the name
	//       supplied is already bound to an object.

	// Amendment: When using OrbixNames, it is necessary to first try bind
	// and then rebind, as rebind on it's own will throw a NotFoundexception if
	// the Name has not already been bound. [This is incorrect behaviour -
	// it should just bind].
	
	catch(CORBA::COMM_FAILURE& ex) {
		std::cerr << "Caught system exception COMM_FAILURE -- unable to contact the naming service.\n";
		return 0;
	}
	catch(CORBA::SystemException&) {
		std::cerr << "Caught a CORBA::SystemException while using the naming service.\n";
		return 0;
	}

	return 1;
}




std::string mem_use ()
{
	std::fstream memfile;
	std::string memory;
	char buffer[256];
	memfile.open ("/proc/self/statm", std::ios::in);
	memfile.getline (buffer, 100);
	return (buffer);
}


