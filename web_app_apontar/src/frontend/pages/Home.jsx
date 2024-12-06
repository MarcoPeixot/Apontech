import React from "react";
import { Link } from "react-router-dom"; // Importar o Link para navegação
import "../../assets/styles/Home.css"; // Arquivo de estilos
import {
  FaHome,
  FaChartBar,
  FaUserGraduate,
  FaUnlockAlt,
  FaChalkboardTeacher,
  FaClock,
  FaUserFriends,
  FaSignOutAlt,
} from "react-icons/fa"; // Ícones

export default function Home() {
  return (
    <div className="home-container">
      {/* Menu Lateral */}
      <aside className="sidebar">
        <ul>
          <li>
            <FaHome className="icon" /> <Link to="/home">Home</Link>
          </li>{" "}
          {/* Navega para Home */}
          
        
          <li>
            <FaUserGraduate className="icon" /> <Link to="/alunos">Alunos</Link>
          </li>{" "}
          {/* Navega para Alunos */}
          
          <li>
            <FaChalkboardTeacher className="icon" />{" "}
            <Link to="/professores">Professores</Link>
          </li>{" "}
          {/* Exemplo */}
          <li>
            <FaClock className="icon" />{" "}
            <Link to="/presenca">Marcação de Presença</Link>
          </li>{" "}
          {/* Exemplo */}
          <li>
            <FaUserFriends className="icon" />{" "}
            <Link to="/visitantes">Visitantes</Link>
          </li>{" "}
          {/* Exemplo */}
          <li>
            <FaSignOutAlt className="icon" /> <Link to="/sair">Sair</Link>
          </li>{" "}
          {/* Exemplo */}
        </ul>
      </aside>

      {/* Conteúdo Principal */}
      <main className="main-content">
        <div className="welcome-message">
          <h1>
            Seja Bem-Vinda, <br /> Ana Carolina 😊
          </h1>

          <div className="home-image-container">
            <img src="../assets/images/instituto-apontar.png.webp" alt="Equipe Apontech" />
          </div>
        </div>
      </main>
    </div>
  );
}