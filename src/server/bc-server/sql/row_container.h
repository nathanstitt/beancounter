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


#ifndef _ROW_CONTAINER_H_
#define _ROW_CONTAINER_H_


#include <vector>
#include <string>
#include "bc-server/sql/base_field.h"

namespace SQL{
	//! simple container to hold rows for the use of recordset
	class row_container {
	public:
		//! iterator
		typedef std::vector<base_field*>::iterator iterator;
		//! const iterator
		typedef std::vector<base_field*>::const_iterator const_iterator;
		//! ctor
		row_container();
		//! copy ctor
		row_container( const row_container &rc );
		//! assignment operator
		row_container& operator=(const row_container& rc);
		//! add a field
		bool add_field( SQL::base_field &field );
		//! get field at index
		base_field* operator[](int index);
		//! get field at index, and attempt to dynamic cast it to type T
		//! obiously T should match the type it was when added using add_field
		template <class T>
		T* get_field( int index ){
			return dynamic_cast<T*>( (*this)[ index ] );
		}
		//! const iterator to begining
		const_iterator begin() const;
		//! const iterator to end
		const_iterator  end() const;
		//! iterator to begining
		iterator begin();
		//! iterator to end
		iterator  end();

		~row_container();
	private:
		std::vector<base_field*> fields_;

	};
}

#endif // _ROW_CONTAINER_H_
