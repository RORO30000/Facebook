#include <iostream>
#include <string>
#include "src/SocialNetworkBackend.hpp"

void print_menu() {
    std::cout << "\n========================================\n";
    std::cout << "      RED SOCIAL BACKEND - C++         \n";
    std::cout << "========================================\n";
    std::cout << "1. Registrar usuario\n";
    std::cout << "2. Buscar usuario (ID o Email)\n";
    std::cout << "3. Eliminar usuario\n";
    std::cout << "4. Crear publicación\n";
    std::cout << "5. Dar Like a publicación\n";
    std::cout << "6. Comentar publicación\n";
    std::cout << "7. Agregar amistad\n";
    std::cout << "8. Buscar camino más corto (BFS)\n";
    std::cout << "9. Ver amigos en común\n";
    std::cout << "10. Sugerencias de amistad\n";
    std::cout << "11. Ver publicaciones de un usuario\n";
    std::cout << "12. Ranking Top Usuarios Más Activos\n";
    std::cout << "13. Ranking Top Publicaciones Más Likeadas\n";
    std::cout << "14. Generar dataset sintético masivo\n";
    std::cout << "15. Ejecutar benchmarks de rendimiento\n";
    std::cout << "0. Salir\n";
    std::cout << "Seleccione una opción: ";
}

int main() {
    SocialNetworkBackend backend;

    // Precargar algunos datos iniciales de prueba
    backend.register_user(1, "Ana Perez", "ana@fb.com", "1995-03-12");
    backend.register_user(2, "Carlos Gomez", "carlos@fb.com", "1990-07-22");
    backend.register_user(3, "Sofia Ruiz", "sofia@fb.com", "1998-11-05");
    backend.register_user(4, "Luis Torres", "luis@fb.com", "1988-01-19");

    backend.add_friendship(1, 2);
    backend.add_friendship(2, 3);
    backend.add_friendship(3, 4);
    backend.add_friendship(1, 3); // Triángulo para sugerencias/amigos en común

    backend.create_post(1, 1, "2026-07-31 10:00", "Hola mundo, este es mi primer post!");
    backend.create_post(2, 2, "2026-07-31 11:30", "Aprendiendo estructuras de datos avanzadas en C++.");
    backend.like_post(1);
    backend.like_post(1);
    backend.like_post(2);
    backend.add_comment_to_post(1, 2, "¡Bienvenida Ana!", "2026-07-31 10:15");

    int option = -1;
    do {
        print_menu();
        if (!(std::cin >> option)) {
            break;
        }

        switch (option) {
            case 1: {
                long long id;
                std::string name, email, bd;
                std::cout << "ID numérico: ";
                std::cin >> id;
                std::cout << "Nombre completo: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                std::cout << "Email: ";
                std::cin >> email;
                std::cout << "Fecha de nacimiento (YYYY-MM-DD): ";
                std::cin >> bd;

                if (backend.register_user(id, name, email, bd)) {
                    std::cout << "¡Usuario registrado con éxito!\n";
                } else {
                    std::cout << "Error: El usuario con ID " << id << " ya existe.\n";
                }
                break;
            }
            case 2: {
                int subopt;
                std::cout << "Buscar por: 1. ID  2. Email: ";
                std::cin >> subopt;
                User u;
                if (subopt == 1) {
                    long long id;
                    std::cout << "Ingrese ID: ";
                    std::cin >> id;
                    if (backend.find_user_by_id(id, u)) {
                        std::cout << "Encontrado: " << u << "\n";
                    } else {
                        std::cout << "Usuario no encontrado.\n";
                    }
                } else {
                    std::string email;
                    std::cout << "Ingrese Email: ";
                    std::cin >> email;
                    if (backend.find_user_by_email(email, u)) {
                        std::cout << "Encontrado: " << u << "\n";
                    } else {
                        std::cout << "Usuario no encontrado.\n";
                    }
                }
                break;
            }
            case 3: {
                long long id;
                std::cout << "ID del usuario a eliminar: ";
                std::cin >> id;
                if (backend.delete_user(id)) {
                    std::cout << "Usuario eliminado correctamente.\n";
                } else {
                    std::cout << "No se encontró el usuario.\n";
                }
                break;
            }
            case 4: {
                long long pid, owner;
                std::string ts, text;
                std::cout << "ID de publicación: ";
                std::cin >> pid;
                std::cout << "ID de usuario propietario: ";
                std::cin >> owner;
                std::cout << "Fecha/Hora (ej. 2026-07-31): ";
                std::cin.ignore();
                std::getline(std::cin, ts);
                std::cout << "Texto de la publicación: ";
                std::getline(std::cin, text);

                if (backend.create_post(pid, owner, ts, text)) {
                    std::cout << "¡Publicación creada con éxito!\n";
                } else {
                    std::cout << "Error al crear la publicación (Verifique que el usuario exista).\n";
                }
                break;
            }
            case 5: {
                long long pid;
                std::cout << "ID de publicación para dar Like: ";
                std::cin >> pid;
                if (backend.like_post(pid)) {
                    std::cout << "¡Like agregado con éxito!\n";
                } else {
                    std::cout << "Publicación no encontrada.\n";
                }
                break;
            }
            case 6: {
                long long pid, author;
                std::string text, ts;
                std::cout << "ID de publicación: ";
                std::cin >> pid;
                std::cout << "ID del autor del comentario: ";
                std::cin >> author;
                std::cout << "Texto del comentario: ";
                std::cin.ignore();
                std::getline(std::cin, text);
                std::cout << "Fecha/Hora: ";
                std::getline(std::cin, ts);

                if (backend.add_comment_to_post(pid, author, text, ts)) {
                    std::cout << "¡Comentario agregado con éxito!\n";
                } else {
                    std::cout << "Error al agregar comentario (verifique IDs).\n";
                }
                break;
            }
            case 7: {
                long long u1, u2;
                std::cout << "ID Usuario 1: ";
                std::cin >> u1;
                std::cout << "ID Usuario 2: ";
                std::cin >> u2;
                if (backend.add_friendship(u1, u2)) {
                    std::cout << "¡Amistad agregada con éxito!\n";
                } else {
                    std::cout << "Error al agregar amistad (verifique que ambos usuarios existan).\n";
                }
                break;
            }
            case 8: {
                long long start, end;
                std::cout << "ID Usuario Origen: ";
                std::cin >> start;
                std::cout << "ID Usuario Destino: ";
                std::cin >> end;

                Vector<long long> path;
                if (backend.get_shortest_path(start, end, path)) {
                    std::cout << "Camino más corto encontrado (" << path.size() - 1 << " saltos):\n  ";
                    for (size_t i = 0; i < path.size(); ++i) {
                        std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
                    }
                    std::cout << "\n";
                } else {
                    std::cout << "No existe camino entre los usuarios.\n";
                }
                break;
            }
            case 9: {
                long long u1, u2;
                std::cout << "ID Usuario 1: ";
                std::cin >> u1;
                std::cout << "ID Usuario 2: ";
                std::cin >> u2;

                Vector<long long> common = backend.get_common_friends(u1, u2);
                std::cout << "Amigos en común (" << common.size() << "):\n";
                for (size_t i = 0; i < common.size(); ++i) {
                    User u;
                    if (backend.find_user_by_id(common[i], u)) {
                        std::cout << " - " << u << "\n";
                    }
                }
                break;
            }
            case 10: {
                long long uid;
                std::cout << "ID del usuario para sugerencias: ";
                std::cin >> uid;

                Vector<long long> recs = backend.get_friend_recommendations(uid, 5);
                std::cout << "Sugerencias de amistad (Top 5):\n";
                for (size_t i = 0; i < recs.size(); ++i) {
                    User u;
                    if (backend.find_user_by_id(recs[i], u)) {
                        std::cout << " - " << u << "\n";
                    }
                }
                break;
            }
            case 11: {
                long long uid;
                std::cout << "ID del usuario: ";
                std::cin >> uid;
                Vector<Post> posts = backend.get_user_posts(uid);
                std::cout << "Publicaciones de Usuario " << uid << " (" << posts.size() << "):\n";
                for (size_t i = 0; i < posts.size(); ++i) {
                    std::cout << posts[i] << "\n";
                    const Vector<Comment>& comms = posts[i].get_comments();
                    for (size_t j = 0; j < comms.size(); ++j) {
                        std::cout << comms[j] << "\n";
                    }
                    std::cout << "-----------------------------------\n";
                }
                break;
            }
            case 12: {
                size_t top_n;
                std::cout << "Top N usuarios más activos: ";
                std::cin >> top_n;
                Vector<UserActivity> ranking = backend.get_top_active_users(top_n);
                std::cout << "--- RANKING DE USUARIOS MÁS ACTIVOS ---\n";
                for (size_t i = 0; i < ranking.size(); ++i) {
                    User u;
                    backend.find_user_by_id(ranking[i].get_user_id(), u);
                    std::cout << (i + 1) << ". " << u << " | Score: " << ranking[i].get_score() << "\n";
                }
                break;
            }
            case 13: {
                size_t top_n;
                std::cout << "Top N publicaciones más likeadas: ";
                std::cin >> top_n;
                Vector<Post> top_posts = backend.get_top_liked_posts(top_n);
                std::cout << "--- RANKING DE PUBLICACIONES POPULARES ---\n";
                for (size_t i = 0; i < top_posts.size(); ++i) {
                    std::cout << (i + 1) << ". " << top_posts[i] << "\n";
                }
                break;
            }
            case 14: {
                int u_count, p_count, f_count;
                std::cout << "Número de usuarios (ej. 10000): ";
                std::cin >> u_count;
                std::cout << "Número de publicaciones (ej. 50000): ";
                std::cin >> p_count;
                std::cout << "Número de amistades (ej. 30000): ";
                std::cin >> f_count;
                backend.generate_synthetic_data(u_count, p_count, f_count);
                break;
            }
            case 15: {
                backend.run_benchmarks();
                break;
            }
            case 0:
                std::cout << "Saliendo del sistema...\n";
                break;
            default:
                std::cout << "Opción inválida.\n";
        }
    } while (option != 0);

    return 0;
}
