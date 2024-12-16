import React from "react";
import { Link } from "react-router-dom";
import "../../assets/styles/Home.css";
import {
  FaHome,
  FaUserGraduate,
  FaChalkboardTeacher,
  FaClock,
  FaUserFriends,
  FaSignOutAlt,
} from "react-icons/fa";

export default function Home() {
  return (
    <div className="home-container">
      {/* Menu Lateral */}
      <aside className="sidebar">
        <ul>
          <li>
            <FaHome className="icon" /> <Link to="/home">Home</Link>
          </li>
          <li>
            <FaUserGraduate className="icon" /> <Link to="/alunos">Alunos</Link>
          </li>
          <li>
            <FaChalkboardTeacher className="icon" />{" "}
            <Link to="/professores">Professores</Link>
          </li>
          <li>
            <FaClock className="icon" />{" "}
            <Link to="/presenca">Marcação de Presença</Link>
          </li>
          <li>
            <FaUserFriends className="icon" />{" "}
            <Link to="/visitantes">Visitantes</Link>
          </li>
          <li>
            <FaSignOutAlt className="icon" /> <Link to="/sair">Sair</Link>
          </li>
        </ul>
      </aside>

      {/* Conteúdo Principal */}
      <main className="main-content">
        <div className="welcome-message">
          <h1>
            Seja Bem-Vinda, <br /> Ana Carolina 😊
          </h1>
          <div className="home-image-container">
            <img
              src="../../src/assets/images/instituto-apontar.png"
              alt="Equipe Apontar"
            />
          </div>
        </div>
      </main>
    </div>
  );
}
