import React from "react";
import { useNavigate } from "react-router-dom"; // Importa o hook useNavigate
import "../../assets/styles/Login.css"; // Importa o arquivo de estilos
import { FontAwesomeIcon } from "@fortawesome/react-fontawesome";
import { faUser, faEnvelope } from "@fortawesome/free-solid-svg-icons";

export default function Login() {
  const navigate = useNavigate(); // Inicializa o hook para redirecionar


  return (
    <div className="container">
    <div className="form-container">
      {/* Substituindo o título pelo logo */}
      <img
        src="/instituto-apontar.png.webp"
        alt="Logo Instituto Apontar"
        className="logo"
      />
        <p>Preencha os dados do login para acessar</p>
        <form onSubmit={handleSubmit}>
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
          <button className="btn" type="submit">
            Entrar
          </button>
        </form>
      </div>

      <div className="image-container">
        <img src="../../assets/images/cadastro.png" alt="Sala" />
      </div>
    </div>
  );
}

//export default Cadastro;
