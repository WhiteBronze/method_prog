#pragma once
/**
 * @file rbtree.h
 * @brief Красно-чёрное дерево с возможностью дублирования ключей.
 *
 * Сложность O(log n) для вставки и поиска вне зависимости от порядка вставки данных.
 *
 * Описание RBtree:
 *  1. Каждый узел красный или чёрный.
 *  2. Корень всегда чёрный.
 *  3. Красный узел не может иметь красного потомка.
 *  4. Все пути от узла до листьев содержат одинаковое число чёрных узлов.
 */

#include <string>
#include <vector>
#include "person.h"

/**
 * @class RBTree
 * @brief Красно-чёрное дерево для хранения и поиска объектов Person по full_name.
 */
class RBTree {
private:
    /** @brief Цвет узла. */
    enum Color { RED, BLACK };

    /**
     * @struct Node
     * @brief Узел красно-чёрного дерева.
     */
    struct Node {
        std::string key; ///< Ключ (full_name)
        std::vector<Person> values; ///< Все записи с данным ключом
        Color color = RED; ///< Цвет узла
        Node* left = nullptr; ///< Левый потомок
        Node* right = nullptr; ///< Правый потомок
        Node* parent = nullptr; ///< Родитель

        explicit Node(const std::string& k, Node* nil)
            : key(k), left(nil), right(nil), parent(nil) {}
    };

    Node* nil_; ///< Черный узел
    Node* root_; ///< Корень дерева

    /** @brief Левый поворот вокруг узла x. */
    void rotate_left(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil_) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil_) root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    /** @brief Правый поворот вокруг узла y. */
    void rotate_right(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nil_) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nil_) root_ = x;
        else if (y == y->parent->right) y->parent->right = x;
        else y->parent->left  = x;
        x->right = y;
        y->parent = x;
    }

    /** @brief Восстанавливает правила RB-дерева после вставки узла z. */
    void fix_insert(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotate_left(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotate_right(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotate_right(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotate_left(z->parent->parent);
                }
            }
        }
        root_->color = BLACK;
    }

    /** @brief Ищет узел с заданным ключом. 
    * @return Указатель на узел, или nil_ если не найден.
    */
    Node* find_node(const std::string& key) const {
        Node* cur = root_;
        while (cur != nil_) {
            if (key == cur->key) return cur;
            cur = (key < cur->key) ? cur->left : cur->right;
        }
        return nil_;
    }

    void destroy(Node* node) {
        if (node == nil_) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    RBTree() {
        nil_ = new Node("", nullptr);
        nil_->color = BLACK;
        nil_->left = nil_;
        nil_->right = nil_;
        nil_->parent= nil_;
        root_ = nil_;
    }

    ~RBTree() {
        destroy(root_);
        delete nil_;
    }

    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;

    /**
     * @brief Вставляет запись Person в дерево.
     *
     * Если узел с таким ключом уже существует, добавляет значение в список.
     * Иначе создаёт новый.
     *
     * @param p Объект Person для вставки.
     */
    void insert(const Person& p) {
        Node* existing = find_node(p.full_name);
        if (existing != nil_) {
            existing->values.push_back(p);
            return;
        }

        Node* z = new Node(p.full_name, nil_);
        z->values.push_back(p);


        Node* y = nil_;
        Node* x = root_;
        while (x != nil_) {
            y = x;
            x = (z->key < x->key) ? x->left : x->right;
        }
        z->parent = y;
        if (y == nil_) root_ = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;

        fix_insert(z);
    }

    /**
     * @brief Строит дерево из вектора записей.
     * @param data Исходный вектор Person.
     */
    void build(const std::vector<Person>& data) {
        for (const auto& p : data) {
            insert(p);
        }
    }

    /**
     * @brief Ищет все записи с заданным ключом.
     * @param key Искомое full_name.
     * @return Вектор указателей на найденные записи.
     */
    std::vector<const Person*> search(const std::string& key) const {
        const Node* node = find_node(key);
        std::vector<const Person*> result;
        if (node != nil_) {
            for (const auto& p : node->values) {
                result.push_back(&p);
            }
        }

        return result;
    }
};
