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


namespace sql {

	//! a 'dummy' struct to be given to the field class below, if the observeing features
	//! are not desired
	template<class T>
	struct null_observer {
		typedef typename T::value_type value_type;
		void set_field( sql::base_field *field ) { }
		void unset_field() { }
		value_type operator = (value_type val) {
			value_type ret_val;
			return ret_val;
		}
	};

	//! a temlate class designed to hold the values taken from a database field,
	//! and convert them to the apropriate type.
	//! it can optionaly observe an object when the values have changed, and retrieve the
	//! values from the observeing object for reinsertion back into the database.
	//! This is basically the glue object that is key to mapping rdms values
	//! to objects and back again.

	/** 
	 * @param Conv_func the functor object responsible for converting
	 * the value to and from std::string
	 * @param Observe the object type to observe of the value, and retrieve
	 * the final value from.
	 */
	template <class Conv_func,class Observer = null_observer<Conv_func> >
	class field : public base_field {

	public:
		//! the type to convert to and from
		typedef typename Conv_func::value_type value_type;
		//! the type of the object we are to observe
		typedef Observer observe_obj;
		//! ctor
		field() :
			base_field("",""),
			observe_(0)			
		{
		}

		/** 
		 * @param name the name of the field to get the value from
		 * @param table the table to get it from
		 */
		field( const char* name,
		       const char* table ) :
			base_field(name,table),
			observe_( 0 )
		{
		}

		//! return a copy of the object, observe value is not copied
		virtual field<Conv_func,Observer>* clone() const {
			return new field<Conv_func,Observer>( *this );
		}
		//! return a new instance of the object
		virtual field<Conv_func,Observer>* create() const {
			return new field<Conv_func,Observer>();
		}

		//! set the object to observe and retrieve values from
		void observe( observe_obj* observe){
			observe_ = observe;
			if ( observe_ ) {
				observe_->set_field( this );
				(*observe_)=value_;
			}
		}

		//! set our value
		void set(const value_type &value){
			this->set_is_set( true );
			value_ = value;
			if ( observe_ ){
				(*observe_)=value_;
			}
		}

		//! get our value
		value_type get() const {
			return value_;
		}

		//! dtor
		virtual ~field() { 
			if ( observe_ ) {
				observe_->unset_field();
			}
		}
		//! copy ctor
		field( const field<Conv_func,Observer > &ptr ) :
			base_field( ptr ),
			observe_( 0 ),
			value_( ptr.value_ )
		{
		}

		const field<Conv_func,Observer > &
 		operator=(const field<Conv_func,Observer > &ptr){
 			(base_field)*this = ptr;
 			observe_ = 0;
 			value_ = ptr.value_;
 			return ptr;
 		}
	private:
		virtual void unset_observeing_field(){
			observe_ = 0;
		}
		virtual void set_string_value( const std::string& value ){
			this->set( conv_func.from_string( value ) );
		}

		virtual std::string string_curval() const {
			return conv_func.to_string( value_ );
		}

		Conv_func conv_func;
		observe_obj *observe_;
		value_type value_;
	};
}

#endif // _SQL_FIELD_H_
