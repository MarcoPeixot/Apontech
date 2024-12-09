import React, { useState, useEffect } from "react";
import { BrowserRouter as Router, Routes, Route, Link } from "react-router-dom";
import { supabase } from "./supabaseClient.js";
import "bootstrap/dist/css/bootstrap.min.css";
import Acesso from "./frontend/components/Acesso.jsx";
import CadastroAlunos from "./frontend/components/CadastroAlunos.jsx";
import Registro from "./frontend/components/MqttClient.jsx"
import Dashboard from "./frontend/components/Dashboard.jsx";

const App = () => {
  const [pessoas, setPessoas] = useState([]);
  const [pessoa, setPessoa] = useState({
    nome: "",
    cpf: "",
    data_nascimento: "",
    nome_emergencia: "",
    contato_emergencia: "",
    tipo_acesso: "",
  });

  useEffect(() => {
    fetchPessoas();
  }, []);

  async function fetchPessoas() {
    const { data, error } = await supabase.from("pessoa").select("*");
    if (error) {
      console.error(error);
    } else {
      setPessoas(data);
    }
  }

  async function createPessoa() {
    const { data, error } = await supabase.from("pessoa").insert([pessoa]);
    if (error) {
      console.error(error);
    } else {
      fetchPessoas();
    }
  }

  async function deletePessoa(id_pessoa) {
    const { data, error } = await supabase.from("pessoa").delete().eq("id_pessoa", id_pessoa);
    if (error) {
      console.error(error);
    } else {
      fetchPessoas();
    }
  }

  function handleChange(event) {
    setPessoa((prevFormData) => ({
      ...prevFormData,
      [event.target.name]: event.target.value,
    }));
  }

  return (
    <Router>
      <div className="container">
        <nav>
          <ul className="nav nav-pills">
            <li className="nav-item">
              <Link className="nav-link" to="/">Home</Link>
            </li>
            <li className="nav-item">
              <Link className="nav-link" to="/acesso">Acesso</Link>
            </li>
            <li className="nav-item">
              <Link className="nav-link" to="/cadastro">Cadastro de Alunos</Link>
            </li>
            <li className="nav-item">
              <Link className="nav-link" to="/registro">Registro de presença</Link>
            </li>
            <li className="nav-item">
              <Link className="nav-link" to="/dashboard">Dashboard</Link>
            </li>
          </ul>
        </nav>

        <Routes>
          <Route
            path="/"
            element={<h1>Bem-vindo ao sistema de gerenciamento de pessoas e registros!</h1>}
          />
          <Route
            path="/acesso"
            element={
              <Acesso
                pessoas={pessoas}
                deletePessoa={deletePessoa}
              />
            }
          />
          <Route
            path="/registro"
            element={
              <Registro   
              />
            }
          />
          <Route
            path="/dashboard"
            element={
              <Dashboard 
              />
            }
          />
          <Route
            path="/cadastro"
            element={
              <CadastroAlunos
                pessoa={pessoa}
                handleChange={handleChange}
                createPessoa={createPessoa}
              />
            }
            
          />
        </Routes>
      </div>
    </Router>
  );
};

export default App;
