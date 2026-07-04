#pragma once

#include <iostream>
#include <stdexcept>

namespace mtm {

    template<class T>
    class SortedList {
        struct node {
            const T* value;
            node *next;
            node *prev;

            node()=default;

            node(const T* val) {
                const T* n_val = new T(*val);
                value = n_val;
                next = nullptr;
                prev = nullptr;
            }

            node(const node &head) {
                next = head.next;
                prev = head.prev;
                value = head.value;
            }
            ~node() {
                delete value;
            }
        };

        //head is the first node of the list
        //len is the absolute length of the list
        node head;
        int len = 1;

        void insert_node(const T* val, node &curr) {
            node *tmp = curr.next;
            node *new_node = new node(val);
            curr.next = new_node;
            new_node->prev = &curr;
            if (tmp != nullptr) {
                new_node->next = tmp;
                tmp->prev = new_node;
            }
            //len++;
        }
    public:
        class ConstIterator {
            /**
             * the class should support the following public interface:
             * if needed, use =default / =delete
             *
             * constructors and destructor:
             * 1. a ctor(or ctors) your implementation needs
             * 2. copy constructor
             * 3. operator= - assignment operator
             * 4. ~ConstIterator() - destructor
             *
             * operators:
             * 5. operator* - returns the element the iterator points to
             * 6. operator++ - advances the iterator to the next element
             * 7. operator!= - returns true if the iterator points to a different element
             *
             */
            //index starts at 0(i.e. the first node is index 0)
            int indx = 0;
            const SortedList<T> *s_list;
            node *curr;


        public:
            ConstIterator() = default;

            ConstIterator(SortedList<T> *list) {
                this->s_list = list;
                indx = 0;
                curr = &(list->head);
            }
            ConstIterator(const SortedList<T> *list) {
                this->s_list = list;
                indx = 0;
                curr = &(list->head);
            }

            ConstIterator(const ConstIterator &iter) {
                s_list = iter.s_list;
                indx = iter.indx;
                curr = iter.curr;
            }
            ConstIterator(SortedList<T> *list, const int indx, node* curr) {
                this->s_list = list;
                this->indx = indx;
                this->curr = curr;
            }

            ~ConstIterator() = default;

            const T &operator*() const {
                return *(curr->value);
            }

            ConstIterator &operator++() {
                if (indx == s_list->len) {
                    throw std::out_of_range("Increment out of range");
                }
                indx++;
                curr = curr->next;
                return *this;
            }
            void set_indx(int num) {
                indx = num;
            }
            int get_indx() const {
                return indx;
            }
            node* get_curr() {
                return curr;
            }
            void set_list(SortedList<T>* list) {
                s_list = list;
            }
            void set_list(SortedList<T>* list) const {
                s_list = list;
            }
            void delete_curr_node() {
                delete curr;
            }
            const SortedList<T>* get_list() const{
                return s_list;
            }
            bool operator!=(const ConstIterator &other) const{
                return (indx != other.get_indx() || s_list != other.get_list());
            }
            bool operator!=(const ConstIterator &other) {
                return (indx != other.get_indx() || s_list != other.get_list());
            }
        };


        /**
         *
         * the class should support the following public interface:
         * if needed, use =default / =delete
         *
         * constructors and destructor:
         * 1. SortedList() - creates an empty list.
         * 2. copy constructor
         * 3. operator= - assignment operator
         * 4. ~SortedList() - destructor
         *
         * iterator:
         * 5. class ConstIterator;
         * 6. begin method
         * 7. end method
         *
         * functions:
         * 8. insert - inserts a new element to the list
         * 9. remove - removes an element from the list
         * 10. length - returns the number of elements in the list
         * 11. filter - returns a new list with elements that satisfy a given condition
         * 12. apply - returns a new list with elements that were modified by an operation
         */


        SortedList() {
            len = 0;
            head = node();
        }

        SortedList(const SortedList<T> &list) {
            len = list.len;
            head = node(list.head.value);
        }

        SortedList<T> &operator=(const SortedList<T> &list) {
            if (this == &list) {
                return *this;
            }
            SortedList<T> temp(list);
            swap(temp, *this);
            return *this;
        }

        ~SortedList() {
            ConstIterator iter = this->begin();
            ++iter;
            node *current;
            while (iter != this->end()) {
                current = iter.get_curr();
                ++iter;
                delete current;
            }
        }

        void insert(const T &val) {
            for (ConstIterator iter = this->begin(); iter != this->end(); ++iter) {
                if (iter.get_indx() == len - 1) {
                    insert_node(&val, *(iter.get_curr()));
                    len++;
                    return;
                }
                if (*iter > val) {
                    insert_node(&val, *(iter.get_curr()));
                    len++;
                    return;
                }
            }
        }


        void remove(ConstIterator iter) {
            iter.get_curr()->prev->next = iter.get_curr()->next;
            iter.get_curr()->next->prev = iter.get_curr()->prev;
            iter.delete_curr_node();
            len--;
        }

        int length() const {
            return len;
        }

        template<class condition>
        SortedList<T> &filter(const condition &cond) const {
            auto* new_head = new SortedList<T>();
            for (ConstIterator iter = this->begin(); iter != this->end(); ++iter) {
                if (cond(*iter)) {
                    (*new_head).insert(*iter);
                }
            }
            return *new_head;
        }

        template<typename operation>
        SortedList<T> &apply(const operation op) const {
            auto* new_head = new SortedList();
            for (ConstIterator iter = this->begin(); iter != this->end(); ++iter) {
                (*new_head).insert(op(*iter));
            }
            return *new_head;
        }

        ConstIterator begin() {
            ConstIterator iter = ConstIterator(this);
            return iter;
        }
        ConstIterator begin() const {
            ConstIterator iter = ConstIterator(this);
            return iter;
        }

        ConstIterator end() {
            ConstIterator iter;
            iter.set_list(this);
            iter.set_indx(len);
            return iter;
        }
        ConstIterator end() const {
            ConstIterator iter;
            iter.set_list(this);
            iter.set_indx(len);
            return iter;
        }

        static void swap(SortedList<T> &a, SortedList<T> &b) {
            int tmp = a.len;
            a.len = b.len;
            b.len = tmp;
            node tmp_node = node(a.head);
            a.head = node(b.head);
            b.head = node(tmp_node);
        }
    };


}
