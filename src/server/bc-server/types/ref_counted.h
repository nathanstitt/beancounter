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



#ifndef _TYPES_REF_COUNTED_
#define _TYPES_REF_COUNTED_

#include <string>

#include "bc-corba/beancounter.h"
#include "bc-server/sql/base_field.h"
#include "omnithread.h"

namespace TYPES {
	class ref_counted_i :
		public virtual POA_TYPES::ref_counted
	{
	public:
		//! destroy instance 
		//! ( remove from POA )
		virtual void destroy();
		//! dtor
		virtual ~ref_counted_i();
		//! increment reference count. 
		//! Unlike the 'real' RefCountServantBase,
		//! This needs  to be called if you wish
		//! to retain a pointer to object, as
		//! our reference count starts out a 0
		void _add_ref();
		//! remove reference, once count
		//! drops to zero, will delete
		void _remove_ref();
	protected:
		ref_counted_i();
	private:
		ref_counted_i( const ref_counted_i & );
		ref_counted_i& operator=( const ref_counted_i & );
		int count_;
		omni_mutex count_mutex_;
	  };

};

#endif // _TYPES_REF_COUNTED
