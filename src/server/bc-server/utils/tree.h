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

#ifndef _UTILS_TREE_H_
#define _UTILS_TREE_H_

#include "bc-server/utils/log.h"
#include "omnithread.h"
#include <list>


namespace utils {

	//! A generic tree class, that organizes data
	// in a tree.  It performs no balanceing or sorting.
	template<class T>
	class tree {
	public:
		/* tree's iterator class to interator of it's children */
		typedef typename std::list<T*>::iterator iterator;
		typedef typename std::list<T*>::iterator const_iterator;

		//! return parent of current node, or 
		//! NULL if this node is root
		T* parent(){
			return parent_;
		}

		//! change parent of node to new_parent
		bool set_parent( T *new_parent ){
			bool ret_val = false;
			if ( parent_->remove_child( this ) ){
				if (  new_parent->add_child( this ) ){
					ret_val = true;
				} else {
					(*LOG(LOG_ERR,"utils::tree")) << "failed to add child\n";
				}
			} else {
				(*LOG(LOG_ERR,"utils::tree")) << "failed remove child\n";
			}
			return ret_val;
		}

		//! is this node the root of our tree?
		bool is_root(){
			// here we rely on the fact that if we
			// are parent, our parent_ ptr is set to 0
		       return  ! parent_;
		}

		//! are we a parent of node?
		bool is_parent( T* node ){
			bool ret_val = false;
			if ( node == this ) {
					ret_val = true;
			} else if (parent_) {
				ret_val = parent_->is_parent( node );
			}
			return ret_val;
		}

		//! iterator to first child node
		iterator begin(){
			return children_.begin();
		};
		//! iterator to last child node (end)
		iterator end(){
			return children_.end();
		};

		//! iterator to first child node
		const_iterator begin() const {
			return children_.begin();
		};
		//! iterator to last child node (end)
		const_iterator end() const{
			return children_.end();
		};

		//! are we a child of node?
		bool is_child ( T* node ){
			bool ret_val = false;
			for ( iterator cur_child = children_.begin(); cur_child != children_.end(); cur_child++){
				if ( (*cur_child) == node || ( (*cur_child)->is_child( node ) )) {
					ret_val = true;
					break;
				}
			}
			return ret_val;
		}


		//! return number of children this node has
		int num_children(){
			return children_.size();
		}


	protected:
		//! ctor
		tree() {
			parent_ = 0;
		}

		//! dtor
		virtual ~tree(){
			for ( iterator cur_child = children_.begin(); cur_child != children_.end(); cur_child++){
				delete (*cur_child);
			}
		}
	private:
		// do the grunt work of adding child
		inline bool add_child( T* node ){
			mutex_.lock();
			children_.push_front(node);
			node->iterator_ = children_.begin();
			mutex_.unlock();
			return true;
		}

		// do the grunt work of removeing a child
		inline bool remove_child( T* node ){
			mutex_.lock();
			children_.erase( node->iterator_ );
			mutex_.unlock();
			return true;
		}

		std::list<T*> children_;

		T *parent_;

		iterator iterator_;
		omni_mutex mutex_;
	};
}

#endif // _UTILS_TREE_H_
