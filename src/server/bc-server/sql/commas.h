/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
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

#ifndef _SQL_COMMAS_H_
#define _SQL_COMMAS_H_

#include <string>
#include <iostream>
namespace SQL {
	//! simple class to return commas every time except the first time it is used
	class commas {
	public:
		//! ctor
		commas();
		//! return a comma unless it is the first time used
		char get();
		//! return number of times get was called
		int times_called() const;
		//!  reset times_called to 0
		void reset();
	private:
		int times_called_;
	};
}

std::ostream & operator << ( std::ostream& out_stream, const SQL::commas& comma );

#endif // _SQL_COMMAS_H_

