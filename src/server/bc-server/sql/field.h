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

	template <class CONV_FUNC,class NOTIFY_OBJ = null_notify<CONV_FUNC> >
	class field : public base_field {

	public:
		typedef typename CONV_FUNC::value_type value_type;
		typedef NOTIFY_OBJ notify_obj;

		field() :
			base_field("",""),
			notify_(0)			
		{

		}

		field( const std::string& name,
		       const std::string& table ) :
			base_field(name,table),
			notify_( 0 )
		{
			if ( notify_ ){
				notify_->set_field( this );
			}
		}

		virtual field<CONV_FUNC,NOTIFY_OBJ>* clone() const {
			return new field<CONV_FUNC,NOTIFY_OBJ>( *this );
		}

		virtual field<CONV_FUNC,NOTIFY_OBJ>* create() const {
			return new field<CONV_FUNC,NOTIFY_OBJ>();
		}

		void set_notify( notify_obj* notify){
			notify_ = notify;
			if ( notify_ ) {
				notify_->set_field( this );
				(*notify_)=value_;
			
			}
		}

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

		value_type get() const {
			return value_;
		}

		virtual ~field() { 
			if ( notify_ ) {
				notify_->unset_field();
			}
		}
		field( const field<CONV_FUNC,NOTIFY_OBJ > &ptr ) :
			base_field( ptr.name() , ptr.table_name() ),
			notify_( 0 )
		{
			
		}
		virtual void unset_notifying_field(){
			notify_ = 0;
		}
	private:
		virtual void unset_field(){
			notify_=0;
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
