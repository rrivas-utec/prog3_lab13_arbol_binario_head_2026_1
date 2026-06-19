
#ifndef PROG3_LAB13_ARBOL_BINARIO_HEAD_2026_1_PQUEUE_UTEC_H
#define PROG3_LAB13_ARBOL_BINARIO_HEAD_2026_1_PQUEUE_UTEC_H

#include <vector>
#include <functional>

namespace utec {
    template<
    class T,
    class Container = std::vector<T>,
    class Compare = std::less<typename Container::value_type>
    >
    class priority_queue {
    public:
        void push(const T& x) {
            cnt.push_back(x);
            percolate_up(cnt.size() - 1);
        }
        void pop() {
            if (cnt.empty()) { throw std::runtime_error("heap is empty"); }
            std::swap(cnt.back(), cnt.front());
            cnt.pop_back();
            percolate_down(0);
        }
        [[nodiscard]] bool empty() const { return cnt.empty(); }

        T top() const {
            return cnt.front();
        }
    private:
        Container cnt;
        Compare comp;   // Callables del tipo predicate => bool(T, T)
        static int left_child(const T& idx) { return idx * 2 + 1; }
        static int right_child(const T& idx) { return idx * 2 + 2; }
        static int parent(const T& idx) { return (idx - 1) / 2; }

        static bool is_root(const T& idx) { return idx == 0; }

        bool has_left_child(const T& idx) {
            return left_child(idx) < cnt.size();
        }

        bool has_right_child(const T& idx) {
            return right_child(idx) < cnt.size();
        }

        void percolate_up(T idx) {
            while (!is_root(idx)) {
                int parent_idx = parent(idx);
                // Si hijo (idx) es menor que el padres (parent_idx) se detiene
                if (comp(cnt[idx], cnt[parent_idx])) break;
                // Intercambio del valores entre el hijo y el padre
                std::swap(cnt[idx], cnt[parent_idx]);
                // Actualización del indice
                idx = parent_idx;
            }
        }
        void percolate_down(T idx) {
            // Mientras tenga un hijo
            while (has_left_child(idx)) {
                // Para seleccionar el hijo (mayor - max heap) (menor - min heap)
                int selected_idx = left_child(idx);
                if (has_right_child(idx) && comp(cnt[selected_idx], cnt[right_child(idx)])) {
                        selected_idx = right_child(idx);
                }
                if (comp(cnt[selected_idx], cnt[idx])) break;
                std::swap(cnt[idx], cnt[selected_idx]);
                idx = selected_idx;
            }
        }
        void heapify() {
            int idx = parent(cnt.size() - 1);
            while (idx >= 0) {
                percolate_down(idx);
                --idx;
            }
        }
    };

}

#endif //PROG3_LAB13_ARBOL_BINARIO_HEAD_2026_1_PQUEUE_UTEC_H