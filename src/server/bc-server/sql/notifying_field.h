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

#ifndef _SQL_NOTIFYING_FIELD_H_
#define _SQL_NOTIFYING_FIELD_H_

#include "bc-server/sql/field.h"
#include <omnithread.h>


namespace SQL {

	template <class NOTIFY_OBJ,class CONV_FUNC >
	class notifying_field : public field {

	public:
		typedef typename CONV_FUNC::value_type value_type;
		typedef NOTIFY_OBJ notify_obj;

		notifying_field() :
			field("",""),
			notify_(0)			
		{

		}

		notifying_field( const std::string& name,
				 const std::string& table,
				 notify_obj* notify=0 ) :
			field(name,table),
			notify_(notify)			
		{
			if ( notify_ ){
				notify_->set_field( this );
			}
		}

		virtual notifying_field<NOTIFY_OBJ,CONV_FUNC>* clone() const {
			return new notifying_field<NOTIFY_OBJ,CONV_FUNC>( *this );
		}

		virtual notifying_field<NOTIFY_OBJ,CONV_FUNC>* create() const {
			return new notifying_field<NOTIFY_OBJ,CONV_FUNC>();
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

		value_type get(){
			return value_;
		}

		virtual ~notifying_field() { 
			if ( notify_ ) {
				notify_->unset_field();
			}
		}
		notifying_field( const notifying_field<NOTIFY_OBJ,CONV_FUNC > &ptr ) :
			field( ptr.name_ , ptr.table_ ),
			notify_( 0 )
		{
			
		}
	private:
		virtual void unset_notifying_field(){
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

#endif // _SQL_NOTIFYING_FIELD_H_
