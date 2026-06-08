#pragma once
/**
 * @file bst.h
 * @brief Бинарное дерево поиска (BST) с поддержкой дублирующихся ключей.
 *
 * Реализует классическое BST: каждый узел хранит ключ и список
 * всех значений с этим ключом (для поддержки неуникальных ключей).
 * Дубликаты хранятся в том же узле.
 *
 * Сложность:
 *  - Вставка: O(h), где h — высота дерева; O(n) в худшем
 *  - Поиск: O(h)
 */

#include <string>
#include <vector>
#include "person.h"

/**
 * @class BST
 * @brief Бинарное дерево для хранения и поиска Person по full_name.
 */
class BST {
private:
    /**
     * @struct Node
     * @brief Узел BST.
     */
    struct Node {
        std::string key; ///< Ключ (full_name)
        std::vector<Person> values; ///< Все записи с данным ключом
        Node* left = nullptr; ///< Левый потомок
        Node* right = nullptr; ///< Правый потомок

        explicit Node(const std::string& k) : key(k) {}
    };

    Node* root_ = nullptr; ///< Корень дерева

    /** @brief Рекурсивная вставка узла. */
    void insert_node(Node*& node, const Person& p) {
        if (!node) {
            node = new Node(p.full_name);
            node->values.push_back(p);
            return;
        }

        if (p.full_name == node->key) {
            node->values.push_back(p);
        } else if (p.full_name < node->key) {
            insert_node(node->left, p);
        } else {
            insert_node(node->right, p);
        }
    }

    /** @brief Рекурсивный поиск узла по ключу. */
    const Node* find_node(const Node* node, const std::string& key) const {
        if (!node) return nullptr;
        if (key == node->key) return node;
        if (key < node->key)  return find_node(node->left, key);
        return find_node(node->right, key);
    }

    /** @brief Рекурсивное удаление всех узлов. */
    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() = default;

    ~BST() { 
        destroy(root_); 
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    /**
     * @brief Вставляет запись в дерево.
     * @param p Объект Person для вставки.
     */
    void insert(const Person& p) {
        insert_node(root_, p);
    }

    /**
     * @brief Строит дерево из вектора записей.
     * @param data Исходный вектор Person.
     */
    void build(const std::vector<Person>& data) {
        for (const auto& p : data)
            insert(p);
    }

    /**
     * @brief Ищет все записи с заданным ключом.
     * @param key Искомое full_name.
     * @return Вектор указателей на найденные записи.
     */
    std::vector<const Person*> search(const std::string& key) const {
        const Node* node = find_node(root_, key);
        std::vector<const Person*> result;
        if (node) {
            for (const auto& p : node->values) {
                result.push_back(&p);
            }   
        }

        return result;
    }
};
