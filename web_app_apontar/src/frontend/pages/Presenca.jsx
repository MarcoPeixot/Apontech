import React, { useState } from "react";
import {
  Table,
  TableBody,
  TableCell,
  TableContainer,
  TableHead,
  TableRow,
  Paper,
  IconButton,
  Button,
  TextField,
  Dialog,
  DialogActions,
  DialogContent,
  DialogTitle,
} from "@mui/material";
import { Delete, Edit, Add } from "@mui/icons-material";
import FingerprintIcon from "@mui/icons-material/Fingerprint";
import {
  FaHome,
  FaChartBar,
  FaUserGraduate,
  FaUnlockAlt,
  FaChalkboardTeacher,
  FaClock,
  FaUserFriends,
  FaSignOutAlt,
} from "react-icons/fa";
import { Link } from "react-router-dom";
import "../../assets/styles/Presenca.css";

const Professores = () => {
  const [professores, setProfessores] = useState([
    {
      id: "#10101",
      nome: "Maria Silva",
      dataRegistro: "2023-12-01",
      horarioEntrada: "08:00",
      horarioSaida: "16:00",
    },
    {
      id: "#20202",
      nome: "João Pereira",
      dataRegistro: "2023-12-02",
      horarioEntrada: "09:00",
      horarioSaida: "",
    
    },
  ]);

  const [filter, setFilter] = useState(""); // Estado para filtro
  const [open, setOpen] = useState(false); // Controle do modal
  const [isEditing, setIsEditing] = useState(false); // Indica se estamos editando
  const [novoProfessor, setNovoProfessor] = useState({
    id: "",
    nome: "",
  });

 
  
  // Fechar o modal
  const handleClose = () => setOpen(false);
 


  // Filtrar professores por nome ou CPF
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
            <FaChartBar className="icon" />{" "}
            <Link to="/dashboard">Dashboard</Link>
          </li>
          <li>
            <FaUserGraduate className="icon" /> <Link to="/alunos">Alunos</Link>
          </li>
          <li>
            <FaUnlockAlt className="icon" />{" "}
            <Link to="/liberacao">Liberação de Acesso</Link>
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
{/*MAINNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNN*/} 
      {/* Conteúdo Principal */}
      <main className="main-content-professores">
        <h1>Marcação de Presença</h1>
     
        

        {/* Tabela de Professores */}
        <TableContainer component={Paper}>
          <Table>
            <TableHead>
              <TableRow>
                <TableCell style={{ fontWeight: "bold" }}>ID</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Nome</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Data de Registro</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Horário Entrada</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Horário Saída</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Presença</TableCell>
                
              </TableRow>
            </TableHead>
            <TableBody>
              {professoresFiltrados.map((professor) => (
                <TableRow key={professor.id}>
                  <TableCell>{professor.id}</TableCell>
                  <TableCell>{professor.nome}</TableCell>
                  <TableCell>{professor.dataRegistro}</TableCell>
                  <TableCell>
                    {professor.horarioEntrada || "Não registrado"}
                  </TableCell>
                  <TableCell>
                    {professor.horarioSaida || "Não registrado"}
                 
                 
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

export default Professores;
