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

#include "bc-server/utils/tuples.h"
#include <iostream>
namespace sql {


	template <class C>
	inline void select_as_into_container(const utils::tuples::null_type&, C container) { };

	template <class H, class Ta, class C>
	inline void select_as_into_container( utils::tuples::cons<H, Ta>& x,  C container ) {
		*container++ =  x.get_head().select_as();
		select_as_into_container( x.get_tail(),container );
	}
	

	template <class C>
	inline void copy_ref_into_container(const utils::tuples::null_type&, C container) { };

	template <class H, class Ta, class C>
	inline void copy_ref_into_container( utils::tuples::cons<H, Ta>& x,  C container ) {
		*container++ =  &x.get_head();
		copy_ref_into_container( x.get_tail(),container );
	}

	template <class C>
	inline void assign_from_container(const utils::tuples::null_type&, C container) { };

	template <class H, class Ta, class C>
	inline void assign_from_container( utils::tuples::cons<H, Ta>& x,  C container ) {
		x.get_head().string_set( *container++ );
		assign_from_container( x.get_tail(),container );
	}



	struct null_field {
		typedef null_field head_type;
		typedef null_field tail_type;
	};
};
