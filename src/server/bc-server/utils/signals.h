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

#ifndef _STARTUP_TASKS_H_
#define _STARTUP_TASKS_H_

#include <string>
#include "bc-corba/beancounter.h"

namespace utils {
	//! base class for a callback.  Clients should inherit from
	//! this override the startup, shutdown, or hup methods as they wish
	//! and then pass the object to register_callback below
	struct callback {
		virtual callback* clone() const = 0;
		virtual std::string name() const = 0;
		virtual bool startup();
		virtual bool shutdown();
		virtual bool hup();
	};
	//! register a callback
	extern void register_callback( const ::utils::callback& call );


	struct initialize_objects {
		bool operator()();
	};
	extern bool startup( CORBA::ORB_var& orb_cp );
	extern bool hup();
	extern bool shutdown();
};



#endif // _STARTUP_TASKS_H_
