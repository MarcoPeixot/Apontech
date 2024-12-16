import React, { useState } from "react";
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

const Professor = () => {
  // Estado do campo de busca
  const [filter, setFilter] = useState("");

  // Estado da lista de professores (exemplo de dados)
  const [professores, setProfessores] = useState([
    {
      id: 1,
      nome: "João Silva",
      cpf: "123.456.789-00",
      dataRegistro: "2024-06-01",
      horarioEntrada: "08:00",
      horarioSaida: "17:00",
    },
    {
      id: 2,
      nome: "Maria Souza",
      cpf: "987.654.321-00",
      dataRegistro: "2024-06-02",
      horarioEntrada: "09:00",
      horarioSaida: "18:00",
    },
  ]);

  // Filtra os professores com base no valor do campo de busca
  const professoresFiltrados = professores.filter((professor) =>
    professor.nome.toLowerCase().includes(filter.toLowerCase()) ||
    professor.cpf.includes(filter)
  );

  // Handlers para ações
  const handleEdit = (professor) => {
    console.log("Editar professor:", professor);
  };

  const handleDelete = (id) => {
    setProfessores(professores.filter((professor) => professor.id !== id));
  };

  const handleOpen = () => {
    console.log("Abrir modal para criar professor");
  };

  return (
    <main className="main-content-professores">
      <h1>Gestão de Professores</h1>
      <div className="filter-and-button-container">
        <TextField
          className="filter-input"
          label="Buscar por nome ou CPF"
          variant="outlined"
          value={filter}
          onChange={(e) => setFilter(e.target.value)}
        />
        <Button
          className="create-button"
          variant="contained"
          onClick={handleOpen}
        >
          Criar Novo Professor
        </Button>
      </div>

      <TableContainer component={Paper}>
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
                <TableCell>
                  {professor.horarioEntrada || "Não registrado"}
                </TableCell>
                <TableCell>
                  {professor.horarioSaida || "Não registrado"}
                </TableCell>
                <TableCell>
                  <IconButton
                    color="primary"
                    onClick={() => handleEdit(professor)}
                  >
                    <Edit />
                  </IconButton>
                  <IconButton
                    color="error"
                    onClick={() => handleDelete(professor.id)}
                  >
                    <Delete />
                  </IconButton>
                </TableCell>
              </TableRow>
            ))}
          </TableBody>
        </Table>
      </TableContainer>
    </main>
  );
};

export default Professor;
