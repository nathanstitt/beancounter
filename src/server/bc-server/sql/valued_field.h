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

	template <class CONV_FUNC >
	class valued_field : public field {

	public:

		typedef typename CONV_FUNC::value_type value_type;
 
		valued_field( const std::string name,const std::string& table) :
			field(name,table)
		{

		}

		valued_field() :
			field("","")
		{

		}

		valued_field( const valued_field<CONV_FUNC > &ptr ) :
			field( ptr.name_,ptr.table_ ),
			value_ ( ptr.value_ )
		{

		}

		virtual valued_field<CONV_FUNC>* clone() const {
			return new valued_field<CONV_FUNC>( *this );
		}

		virtual valued_field<CONV_FUNC>* create() const {
			return new valued_field<CONV_FUNC>();
		}

		void set_value( value_type value){
			if ( ! this->is_set() ) {
				this->string_set( conv_func.to_string( value ) );
			} else {
				value_ = value;
			}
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
			this->set_value( conv_func.from_string( value ) );
		}

		virtual std::string string_curval() const {
			return conv_func.to_string( value_ );
		}

		CONV_FUNC conv_func;
		value_type value_;
	
	};
}

#endif // _SQL_VALUED_FIELD_H_
