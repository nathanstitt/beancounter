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
	class row_container {
	public:
		typedef std::vector<base_field*>::iterator iterator;
		typedef std::vector<base_field*>::const_iterator const_iterator;

		row_container();
		row_container( const row_container &rc );
		row_container& operator=(const row_container& rc);

		bool add_field( SQL::base_field &field );
		base_field* operator[](int index);

		template <class T>
		T* get_field( int index ){
			return dynamic_cast<T*>( (*this)[ index ] );
		}

		const_iterator begin() const;
		const_iterator  end() const;
		iterator begin();
		iterator  end();

		~row_container();
	private:
		std::vector<base_field*> fields_;

	};
}

#endif // _ROW_CONTAINER_H_
