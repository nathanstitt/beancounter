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

#include "bc-corba/beancounter.h"
#include "bc-corba/perms.h"
#include "bc-client/utils/cb_ptr.h"
#include <iostream>

static CORBA::Object_ptr getObjectReference(CORBA::ORB_ptr orb);

int
main (int argc, char **argv) 
{

	try {
		CORBA::ORB_var orb = CORBA::ORB_init(argc, argv, "omniORB4");

		CORBA::Object_var obj = getObjectReference(orb);

		users::login_ptr login = users::login::_narrow(obj);

		

		if( CORBA::is_nil( login ) ) {
			std::cerr << "Can't narrow reference to type user (or it was nil)." << std::endl;
			return 1;
		}

		users::user_var user = login->attempt( "nas","test" );
		if ( ! CORBA::is_nil( user ) ){
			//			std::cout << "check perm: " << user->has_perm( perms::core::code,perms::core::users::add::id ) << std::endl;

		}

		login->logout();
		
// 		{
// 			users::login_ptr = user_ref->password();
// 			utils::cb_ptr<types::string_obj_ptr> passwd =  
// 			std::cout << passwd->get() << std::endl;
// 			//			std::string a;
// 			//			std::cin >> a;
// 		}

		CORBA::release( obj );
		orb->destroy();
	}
	catch(CORBA::COMM_FAILURE& ex) {
		std::cerr << "Caught system exception COMM_FAILURE -- unable to contact the "
			  << "object." << std::endl;
	}
	catch(CORBA::SystemException&) {
		std::cerr << "Caught CORBA::SystemException." << std::endl;
	}
	catch(CORBA::Exception&) {
		std::cerr << "Caught CORBA::Exception." << std::endl;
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
	return 0;
}

static CORBA::Object_ptr
getObjectReference(CORBA::ORB_ptr orb)
{
	CosNaming::NamingContext_var rootContext;
  
	try {
		// Obtain a reference to the root context of the Name service:
		CORBA::Object_var obj;
		obj = orb->resolve_initial_references("NameService");

		// Narrow the reference returned.
		rootContext = CosNaming::NamingContext::_narrow(obj);
		if( CORBA::is_nil(rootContext) ) {
			std::cerr << "Failed to narrow the root naming context." << std::endl;
			return CORBA::Object::_nil();
		}
	}
	catch(CORBA::ORB::InvalidName& ex) {
		// This should not happen!
		std::cerr << "Service required is invalid [does not exist]." << std::endl;
		return CORBA::Object::_nil();
	}


	// Create a name object, containing the name test/context:
	CosNaming::Name name;
	name.length(2);

	name[0].id   = (const char*) "BeanCounter";       // string copied
	name[0].kind = (const char*) "bc-app"; // string copied
	name[1].id   = (const char*) "Login";
	name[1].kind = (const char*) "bc-obj";
	// Note on kind: The kind field is used to indicate the type
	// of the object. This is to avoid conventions such as that used
	// by files (name.type -- e.g. test.ps = postscript etc.)


	try {
		// Resolve the name to an object reference.
		return rootContext->resolve(name);
	}
	catch(CosNaming::NamingContext::NotFound& ex) {
		// This exception is thrown if any of the components of the
		// path [contexts or the object] aren't found:
		std::cerr << "Context not found." << std::endl;
	}
	catch(CORBA::COMM_FAILURE& ex) {
		std::cerr << "Caught system exception COMM_FAILURE -- unable to contact the "
			  << "naming service." << std::endl;
	}
	catch(CORBA::SystemException&) {
		std::cerr << "Caught a CORBA::SystemException while using the naming service."
			  << std::endl;
	}

	return CORBA::Object::_nil();
}
