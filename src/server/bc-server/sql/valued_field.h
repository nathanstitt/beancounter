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

#ifndef _SQL_VALUED_FIELD_FIELD_H_
#define _SQL_VALUED_FIELD_FIELD_H_

#include "bc-server/sql/field.h"

namespace SQL {

	template <class VALUE_TYPE,class TO_STR_FUNC,class FROM_STR_FUNC >
	class valued_field : public field {

	public:

		typedef VALUE_TYPE value_type;
 
		valued_field( const std::string name,const std::string& table) :
			field(name,table)
		{

		}

		void set( value_type value){
			value_ = value;
		}

		value_type get(){
			return value_;
		}

		virtual ~valued_field() { 

		}
	private:
		virtual void unset_notifying_field(){

		}

		virtual void set_string_value( const std::string& value ){
			this->set( from_string_( value ) );
		}

		virtual std::string string_curval(){
			return to_string_( value_ );
		}

		TO_STR_FUNC to_string_;
		FROM_STR_FUNC from_string_;

		value_type value_;
	
	};
}

#endif // _SQL_VALUED_FIELD_H_
