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

#ifndef _SQL_FIELD_H_
#define _SQL_FIELD_H_

#include "bc-server/sql/base_field.h"
#include <omnithread.h>


namespace SQL {

	//! a 'dummy' struct to be given to the field class below, if the notifying features
	//! are not desired
	template<class T>
	struct null_notify {
		typedef typename T::value_type value_type;
		void set_field( SQL::base_field *field ) { }
		void unset_field() { }
		value_type operator = (value_type val) {
			value_type ret_val;
			return ret_val;
		}
	};

	//! a temlate class designed to hold the values taken from a database field,
	//! and convert them to the apropriate type.
	//! it can optionaly notify an object when the values have changed, and retrieve the
	//! values from the notifying object for reinsertion back into the database.
	//! This is basically the glue object that is key to mapping rdms values
	//! to objects and back again.

	/** 
	 * @param CONV_FUNC the functor object responsible for converting
	 * the value to and from std::string
	 * @param NOTIFY_OBJ the object type to notify of the value, and retrieve
	 * the final value from.
	 */
	template <class CONV_FUNC,class NOTIFY_OBJ = null_notify<CONV_FUNC> >
	class field : public base_field {

	public:
		//! the type to convert to and from
		typedef typename CONV_FUNC::value_type value_type;
		//! the type of the object we are to notify
		typedef NOTIFY_OBJ notify_obj;
		//! ctor
		field() :
			base_field("",""),
			notify_(0)			
		{
		}

		/** 
		 * @param name the name of the field to get the value from
		 * @param table the table to get it from
		 */
		field( const std::string& name,
		       const std::string& table ) :
			base_field(name,table),
			notify_( 0 )
		{
		}

		//! return a copy of the object, notify value is not copied
		virtual field<CONV_FUNC,NOTIFY_OBJ>* clone() const {
			return new field<CONV_FUNC,NOTIFY_OBJ>( *this );
		}
		//! return a new instance of the object
		virtual field<CONV_FUNC,NOTIFY_OBJ>* create() const {
			return new field<CONV_FUNC,NOTIFY_OBJ>();
		}

		//! set the object to notify and retrieve values from
		void set_notify( notify_obj* notify){
			notify_ = notify;
			if ( notify_ ) {
				notify_->set_field( this );
				(*notify_)=value_;
			}
		}

		//! set our value
		void set_value(const value_type &value){
			if ( ! this->is_set() ) {
				this->string_set( conv_func.to_string( value ) );
			} else {
				value_ = value;
			}
			if ( notify_ ){
				(*notify_)=value_;
			}
		}

		//! get our value
		value_type get() const {
			return value_;
		}

		//! dtor
		virtual ~field() { 
			if ( notify_ ) {
				notify_->unset_field();
			}
		}
		//! copy ctor
		field( const field<CONV_FUNC,NOTIFY_OBJ > &ptr ) :
			base_field( ptr.name() , ptr.table_name() ),
			notify_( 0 )
		{
		}

	private:
		virtual void unset_notifying_field(){
			notify_ = 0;
		}
		virtual void set_string_value( const std::string& value ){
			this->set_value( conv_func.from_string( value ) );
		}

		virtual std::string string_curval() const {
			return conv_func.to_string( value_ );
		}

		CONV_FUNC conv_func;
		notify_obj *notify_;
		value_type value_;
	};
}

#endif // _SQL_FIELD_H_
