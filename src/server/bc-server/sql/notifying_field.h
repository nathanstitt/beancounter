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

	template <class NOTIFY_OBJ,class VALUE_TYPE,class TO_STR_FUNC,class FROM_STR_FUNC >
	class notifying_field : public field {

	public:
		typedef NOTIFY_OBJ notify_obj;
		typedef VALUE_TYPE value_type;

		notifying_field( const char* name,
				 const char* table,
				 notify_obj* notify=0 ) :
			field(name,table),
			count_( new unsigned int(1) ),
			count_mutex_( new omni_mutex ),
			notify_(notify),
			value_(0),
			is_set_(false)

		{
			if ( notify_ ){
				notify_->set_field( this );
			}
		}

		notifying_field( notify_obj* notify=0 ) :
			field(),
			count_( new unsigned int(1) ),
			count_mutex_( new omni_mutex ),
			notify_(notify),
			value_(0),
			is_set_(false)
		{
			if ( notify_ ){
				notify_->set_field( this );
			}
		}
		
		notifying_field( notifying_field<NOTIFY_OBJ,VALUE_TYPE,TO_STR_FUNC,FROM_STR_FUNC > const &ptr ) :
			field(ptr.name,ptr.table),
			count_( ptr.count_ ),
			count_mutex_( ptr.count_mutex_ ),
			notify_( ptr.notify_ ),
			value_( ptr.value_ ),
			is_set_( ptr.is_set )
			
		{
			count_mutex->lock();
			(*count_) += 1;
			count_mutex->unlock();
			
		
		}

		notifying_field & operator=(const notifying_field<NOTIFY_OBJ,VALUE_TYPE,TO_STR_FUNC,FROM_STR_FUNC >& ptr){
			count_mutex_->lock();
			if (count_ && --(*count_)==0) {
				count_mutex_->unlock();
				delete count_;
				delete count_mutex_;
				if ( notify_ ) {
					notify_->unset_field();
				}
			} else {
				count_mutex_->unlock();
			}
			
			name_ = ptr.name_;
			table_ = ptr.table_;
			count_ = ptr.count_;
			count_mutex_ = ptr.count_mutex_;
			notify_ = ptr.notify_;
			value_ = ptr.value_;
			is_set_ =  ptr.is_set_;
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

		virtual ~notifying_field() { 
			if ( notify_ ) {
				notify_->unset_field();
			}
		}

	private:
		

		unsigned int *count_;
		omni_mutex *count_mutex_;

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

#endif // _SQL_NOTIFYING_FIELD_H_
