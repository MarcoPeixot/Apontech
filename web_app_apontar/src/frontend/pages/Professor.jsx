import React, { useState } from "react";
import { FaHome, FaUserGraduate, FaChalkboardTeacher, FaClock, FaUserFriends, FaSignOutAlt } from "react-icons/fa";
import { Link } from "react-router-dom";
import {
  TextField,
  Button,
  TableContainer,
  Table,
  TableHead,
  TableRow,
  TableCell,
  TableBody,
  Paper,
  IconButton,
} from "@mui/material";
import { Edit, Delete } from "@mui/icons-material";
import "../../assets/styles/Professor.css";

const Professor = () => {
  const [filter, setFilter] = useState("");

  const [professores, setProfessores] = useState([
    { id: 1, nome: "João Silva", cpf: "123.456.789-00", dataRegistro: "2024-06-01", horarioEntrada: "08:00", horarioSaida: "17:00" },
    { id: 2, nome: "Maria Souza", cpf: "987.654.321-00", dataRegistro: "2024-06-02", horarioEntrada: "09:00", horarioSaida: "18:00" },
  ]);

  const professoresFiltrados = professores.filter(
    (professor) =>
      professor.nome.toLowerCase().includes(filter.toLowerCase()) ||
      professor.cpf.includes(filter)
  );

  return (
    <div className="professores-container">
      {/* Sidebar */}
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
      <main className="main-content-professores">
        <h1>Gestão de Professores</h1>
        <div className="filter-and-button-container">
          <TextField
            className="filter-input"
            label="Buscar por nome ou CPF"
            variant="outlined"
            value={filter}
            onChange={(e) => setFilter(e.target.value)}
            size="small"
          />
          <Button
            className="create-button"
            variant="contained"
            onClick={() => console.log("Adicionar Professor")}
          >
            + Adicionar Professor
          </Button>
        </div>

        <TableContainer component={Paper} className="table-container">
          <Table>
            <TableHead>
              <TableRow>
                <TableCell>ID</TableCell>
                <TableCell>Nome</TableCell>
                <TableCell>CPF</TableCell>
                <TableCell>Data de Registro</TableCell>
                <TableCell>Horário Entrada</TableCell>
                <TableCell>Horário Saída</TableCell>
                <TableCell>Ações</TableCell>
              </TableRow>
            </TableHead>
            <TableBody>
              {professoresFiltrados.map((professor) => (
                <TableRow key={professor.id}>
                  <TableCell>{professor.id}</TableCell>
                  <TableCell>{professor.nome}</TableCell>
                  <TableCell>{professor.cpf}</TableCell>
                  <TableCell>{professor.dataRegistro}</TableCell>
                  <TableCell>{professor.horarioEntrada}</TableCell>
                  <TableCell>{professor.horarioSaida}</TableCell>
                  <TableCell>
                    <IconButton color="primary" onClick={() => console.log("Editar Professor")}>
                      <Edit />
                    </IconButton>
                    <IconButton color="error" onClick={() => console.log("Excluir Professor")}>
                      <Delete />
                    </IconButton>
                  </TableCell>
                </TableRow>
              ))}
            </TableBody>
          </Table>
        </TableContainer>
      </main>
    </div>
  );
};

export default Professor;
