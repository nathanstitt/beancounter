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

#ifndef _SQL_INT_FIELD_H_
#define _SQL_INT_FIELD_H_

#include "bc-server/sql/field.h"

namespace SQL {

	template <class NOTIFY_OBJ,class VALUE_TYPE,class TO_STR_FUNC,class FROM_STR_FUNC >
	class notifying_field : public field {

	public:
		typedef NOTIFY_OBJ notify_obj;
		typedef VALUE_TYPE value_type;

		notifying_field( const char* name,
				 const char* table,
				 notify_obj* notify=0 ) :
			field(name,table),
			value_(0),
			is_set_(false),
			notify_(notify)
		{
			if ( notify_ ){
				notify_->set_field( this );
			}
		}

		notifying_field( notify_obj* notify=0 ) :
			field(),
			notify_(notify),
			value_(0),
			is_set_(false)
		{
			if ( notify_ ){
				notify_->set_field( this );
			}
			
		}

		void set_notify( notify_obj* notify){
			notify_ = notify;
			if ( notify_ ) {
				notify_->set_field( this );
				if ( is_set_ ){
					(*notify_)=value_;
				}
			}
		}
		


		void set( value_type value){
			// inform base class we were modified
			this->set_modified( true );
			value_ = value;
			is_set_=true;
			if ( notify_ ){
				(*notify_)=value_;
			}	
		}

		value_type get(){
			return value_;
		}

		virtual ~notifying_field() { }
	private:

		virtual void unset_notifying_field(){
			notify_=0;
		}

		virtual void set_string_value( const std::string& value ){
			this->set( from_string_( value ) );
		}

		virtual std::string string_curval(){
			return to_string_( value_ );
		}

		TO_STR_FUNC to_string_;
		FROM_STR_FUNC from_string_;

		notify_obj *notify_;
		value_type value_;
		bool is_set_;
	};
}

#endif // _SQL_INT_FIELD_H_
