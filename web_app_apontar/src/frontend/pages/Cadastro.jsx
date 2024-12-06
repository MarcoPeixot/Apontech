import React from "react";
import { useNavigate } from "react-router-dom"; // Importa o hook useNavigate
import "../../assets/styles/Cadastro.css"; // Importa o arquivo de estilos
import { FontAwesomeIcon } from "@fortawesome/react-fontawesome";
import { faUser, faEnvelope } from "@fortawesome/free-solid-svg-icons";

export default function Cadastro() {
  const navigate = useNavigate(); // Inicializa o hook para redirecionar

  const handleSubmit = (e) => {
    e.preventDefault(); // Previne o comportamento padrão do formulário
    console.log("Conta criada com sucesso!");
    navigate("/home"); // Redireciona para a página Home
  };

  return (
    <div className="container">
      <div className="form-container">
        <h1>INSTITUTO APONTAR</h1>
        <p>Crie a sua conta</p>
        <form onSubmit={handleSubmit}>
          <div className="input-group">
            <label>Nome</label>
            <div className="input-with-icon">
              <input type="text" placeholder="Digite seu nome" />
              <FontAwesomeIcon icon={faUser} className="icon" />
            </div>
          </div>
          <div className="input-group">
            <label>Email</label>
            <div className="input-with-icon">
              <input type="email" placeholder="Digite seu email" />
              <FontAwesomeIcon icon={faEnvelope} className="icon" />
            </div>
          </div>
          <div className="input-group">
            <label>Senha</label>
            <input type="password" placeholder="Digite sua senha" />
          </div>
          <div className="input-group">
            <label>Confirmar Senha</label>
            <input type="password" placeholder="Confirme sua senha" />
          </div>
          <button className="btn" type="submit">
            Entrar
          </button>
        </form>
      </div>

      <div className="image-container">
        <img src="/cadastro.png" alt="Sala" />
      </div>
    </div>
  );
}
