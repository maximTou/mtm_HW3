#pragma once

#include <iostream>
#include <stdexcept>

namespace mtm {

    template <typename T>
    class SortedList {
        T value;
        SortedList* next;
        SortedList* prev;

        class ConstIterator;

        SortedList<T>& first() {
            SortedList* curr;
            while (prev != nullptr) {
                curr = prev;
            }
            return *curr;
        }
        SortedList<T>& last() {
            SortedList* curr;
            while (next != nullptr) {
                curr = next;
            }
            return *curr;
        }
        void insert_node(const T& val) {
            SortedList<T>* add = new SortedList();
            add->value = val;
            SortedList<T>* curr = next;
            next = add;
            add->prev = this;
            if (curr != nullptr) {
                curr->prev = add;
                add->next = curr;
            }
        }

        public:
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
            value = new T();
            next = nullptr;
            prev = nullptr;
        }
        SortedList(const SortedList<T>& list) {
            value = new T(list.value);
            if (list.next != nullptr) {
                next = new SortedList<T>(list.next);
                next->prev = this;
            } else {
                next = nullptr;
            }
        }
        SortedList<T>& operator=(const SortedList<T>& list) {
            SortedList<T> temp(list);
            std::swap(temp, *this);
            return *this;
        }
        ~SortedList() {
            for (auto head: *this) {
                delete head.value;
                if (head.prev != nullptr) {
                    delete head.prev.prev;
                    delete head.prev.next;
                }
            }
        }
        void insert(const T& val) {
            for (auto curr: *this) {
                if (curr->curr->next == nullptr) {
                    curr.insert_node(val);
                    return;
                }
                if (curr->curr->value == val) {
                    if (curr->next->value != val) {
                        curr.insert_node(val);
                    }
                }
            }
        }
        void remove(SortedList<T>::ConstIterator& node) {
            *node->prev->next = *node->next;
            delete *node;
        }
        int length() {
            int length = 0;
            for (auto head: *this) {
                length++;
            }
            return length;
        }



        ConstIterator& begin() {
            return ConstIterator(&first());
        }
        ConstIterator& end() {
            return ConstIterator(&last());
        }

    };

    template <class T>
    class SortedList<T>::ConstIterator {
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
        const SortedList<T>* curr;
        bool last;
        public:
        ConstIterator() {
            curr = nullptr;
            last = true;
        }

        explicit ConstIterator(const SortedList<T>* list) {
            curr = list;
            if (curr != nullptr) {
                last = false;
            } else {
                last = true;
            }
        }
        ConstIterator(const SortedList<T>::ConstIterator& iter) {
            curr = iter.curr;
            last = iter.last;
        }
        ~ConstIterator()=default;
        const SortedList<T>& operator*() const {
            return *curr;
        }
        ConstIterator& operator++() {
            curr = curr->next;
            if (curr == nullptr) {
                last = true;
            }
            return *this;
        }
        friend bool operator!=(const ConstIterator& iter, const ConstIterator& other);
    };
    template <class T>
    bool operator!=(const typename SortedList<T>::ConstIterator& first, const typename SortedList<T>::ConstIterator& other) {
        return other.curr->value != first.curr->value;
    }
}

