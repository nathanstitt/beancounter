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


#ifndef _UTILS_CB_PTR_H_
#define _UTILS_CB_PTR_H_

#include "bc-corba/beancounter.h"
#include "omnithread.h"

namespace utils {
	template <typename T>
	class cb_ptr {
	public:
		cb_ptr(T ptr) :
			ptr_(ptr),
			count_(	 new unsigned int(1) ),
			count_mutex_( new omni_mutex )	{ }

		cb_ptr( const cb_ptr<T>& ptr) :
			ptr_( ptr.ptr_ ),
			count_( ptr.count_ ),
			count_mutex_ ( ptr.count_mutex_ ) { 
			(*count_)++;
		}

		//! allow use as if was a pointer to
		T operator->() const {
			return ptr_;
		}

		~cb_ptr() {
			count_mutex_->lock();
			if ( --(*count_)==0 ) {

				delete count_;
				ptr_->destroy();

				count_mutex_->unlock();
				delete count_mutex_;

				CORBA::release(ptr_);
			} else {
				CORBA::release(ptr_);
				count_mutex_->unlock();
			}

		}

	private:
		T ptr_;
		unsigned int *count_;
		omni_mutex *count_mutex_;
	};
}

#endif
