import React from "react";
import { BrowserRouter as Router, Routes, Route } from "react-router-dom";
import Cadastro from "./pages/Cadastro";
import Home from "./pages/Home";
import Alunos from "./pages/Alunos"; // Página com a tabela de alunos
import Professor from "./pages/Professor";
import Presenca from "./pages/Presenca"; 


function App() {
  return (
    <Router>
      <Routes>
        <Route path="/" element={<Cadastro />} />
        <Route path="/home" element={<Home />} />
        <Route path="/alunos" element={<Alunos />} /> {/* Nova rota */}
        <Route path="/professores" element={<Professor />} />
        <Route path="/presenca" element={<Presenca />} />
        
      </Routes>
    </Router>
  );
}

export default App;
