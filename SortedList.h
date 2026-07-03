#pragma once

#include <iostream>
#include <stdexcept>

namespace mtm {
    template<typename T>
    class SortedList {
        T value;
        SortedList *next;
        SortedList *prev;

        class ConstIterator;

        SortedList<T> &first() const {
            SortedList *curr = this;
            while (curr->prev != nullptr) {
                curr = curr->prev;
            }
            return *curr;
        }

        SortedList<T> &last() const {
            SortedList *curr = this;
            while (curr->next != nullptr) {
                curr = next;
            }
            return *curr;
        }

        void insert_node(const T &val) {
            SortedList<T> *add = new SortedList();
            add->value = val;
            SortedList<T> *curr = next;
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
            value = T();
            next = nullptr;
            prev = nullptr;
        }

        SortedList(const SortedList<T> &list) {
            value = T(list.value);
            if (list.next != nullptr) {
                next = new SortedList<T>(list.next);
                next->prev = this;
            } else {
                next = nullptr;
            }
        }

        SortedList<T> &operator=(const SortedList<T> &list) {
            if (this == &list) {
                return *this;
            }
            SortedList<T> temp(list);
            std::swap(temp, *this);
            return *this;
        }

        ~SortedList() {
            for (auto head: *this) {
                if (head.prev != nullptr) {
                    delete head.prev.prev;
                    delete head.prev.next;
                }
            }
        }

        void insert(const T &val) {
            for (auto iter: *this) {
                if (iter->curr->next == nullptr) {
                    iter.insert_node(val);
                    return;
                }
                if (iter->curr->value > val) {
                    iter.insert_node(val);
                    return;
                }
                if (iter->curr->value == val) {
                    if (iter->next->value != val) {
                        iter.insert_node(val);
                    }
                }
            }
        }


        void remove(SortedList<T>::ConstIterator &node) {
            *node->prev->next = *node->next;
            delete *node;
        }

        int length() const {
            int length = 0;
            for (auto head: *this) {
                length++;
            }
            return length;
        }

        template<class condition>
        SortedList<T> filter(const condition &cond) const {
            SortedList<T> head;
            for (auto iter: *this) {
                if (cond((*iter)->value)) {
                    head.insert(iter->value);
                }
            }
            return head;
        }

        template<typename operation>
        SortedList<T> apply(const operation op) const {
            SortedList<T> head;
            for (auto iter: *this) {
                head.insert(iter->value.op);
            }
            return head;
        }

        ConstIterator begin() const {
            return ConstIterator(&first());
        }

        ConstIterator end() const {
            SortedList last = last();
            last->next = SortedList();
            return ConstIterator(&last->next);
        }
    };

    template<class T>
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
        const SortedList<T> *curr;
        bool last;

    public:
        ConstIterator() {
            curr = nullptr;
            last = true;
        }

        explicit ConstIterator(const SortedList<T> *list) {
            curr = list;
            last = (list->next == nullptr);
        }

        ConstIterator(const SortedList<T>::ConstIterator &iter) {
            curr = iter->curr;
            last = iter->last;
        }

        ~ConstIterator() = default;

        const SortedList<T> &operator*() const {
            return *curr;
        }

        const ConstIterator &operator++()  {
            if (last) {
                throw std::out_of_range("Cannot increment iterator");
            }
            curr = curr->next;
            return *this;
        }

        friend bool operator!=(const ConstIterator &iter, const ConstIterator &other);
    };

    template<class T>
    bool operator!=(const typename SortedList<T>::ConstIterator &first,
                    const typename SortedList<T>::ConstIterator &other) {
        return other.curr->value != first.curr->value;
    }
}
