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
import "../../assets/styles/Professor.css";

const Professores = () => {
  const [professores, setProfessores] = useState([
    {
      id: "#10101",
      nome: "Maria Silva",
      cpf: "12345678901",
      dataRegistro: "2023-12-01",
      horarioEntrada: "08:00",
      horarioSaida: "16:00",
      digitais: ["DIG-123456"],
    },
    {
      id: "#20202",
      nome: "João Pereira",
      cpf: "98765432100",
      dataRegistro: "2023-12-02",
      horarioEntrada: "09:00",
      horarioSaida: "",
      digitais: [],
    },
  ]);

  const [filter, setFilter] = useState(""); // Estado para filtro
  const [open, setOpen] = useState(false); // Controle do modal
  const [isEditing, setIsEditing] = useState(false); // Indica se estamos editando
  const [novoProfessor, setNovoProfessor] = useState({
    id: "",
    nome: "",
    cpf: "",
    digitais: [],
  });

  // Abrir o modal para criar um novo professor
  const handleOpen = () => {
    setNovoProfessor({
      id: "",
      nome: "",
      cpf: "",
      digitais: [],
    });
    setIsEditing(false);
    setOpen(true);
  };

  // Abrir o modal para editar um professor existente
  const handleEdit = (professor) => {
    setNovoProfessor(professor);
    setIsEditing(true);
    setOpen(true);
  };

  // Fechar o modal
  const handleClose = () => setOpen(false);

  // Salvar ou editar professor
  const handleSaveProfessor = () => {
    if (isEditing) {
      setProfessores((prevProfessores) =>
        prevProfessores.map((professor) =>
          professor.id === novoProfessor.id ? novoProfessor : professor
        )
      );
    } else {
      setProfessores([
        ...professores,
        {
          ...novoProfessor,
          id: `#${Math.floor(Math.random() * 100000)}`,
          dataRegistro: new Date().toISOString().split("T")[0],
          horarioEntrada: "Não registrado",
          horarioSaida: "Não registrado",
        },
      ]);
    }
    handleClose();
  };

  // Atualizar campos do formulário
  const handleChange = (e) => {
    const { name, value } = e.target;
    setNovoProfessor((prevState) => ({ ...prevState, [name]: value }));
  };

  // Capturar digitais
  const handleCaptureDigital = () => {
    setTimeout(() => {
      const newDigital = `DIG-${Math.floor(100000 + Math.random() * 900000)}`;
      setNovoProfessor((prevState) => ({
        ...prevState,
        digitais: [...prevState.digitais, newDigital],
      }));
      alert("Digital capturada com sucesso!");
    }, 2000);
  };

  // Excluir professor com confirmação
  const handleDelete = (id) => {
    const professor = professores.find((professor) => professor.id === id);
    const confirmDelete = window.confirm(
      `Tem certeza que deseja excluir o professor "${professor.nome}"?`
    );
    if (confirmDelete) {
      setProfessores(professores.filter((professor) => professor.id !== id));
      alert(`Professor "${professor.nome}" foi excluído com sucesso!`);
    }
  };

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

        {/* Campo de Filtro */}
        <TextField
          label="Buscar por nome ou CPF"
          variant="outlined"
          style={{
            marginBottom: "10px",
            width: "72%",
            translate: "0% 126%",
          }}
          InputLabelProps={{
            style: {
              fontSize: "13px", // Tamanho do texto do label
              color: "gray", // Cor do texto do label
            },
          }}
          InputProps={{
            style: {
              height: "37px", // Ajustando o padding interno
              alignItems: "center", // Centraliza o texto verticalmente
            },
          }}
          value={filter}
          onChange={(e) => setFilter(e.target.value)} // Atualiza o estado do filtro
        />

        {/* Botão para criar novo professor */}
        <Button
          variant="contained"
          style={{
            backgroundColor: "#B31419",
            color: "white",
            marginBottom: "20px",
            marginLeft: "655px"
          }}
          onClick={handleOpen}
        >
          Criar Novo Professor
        </Button>

        {/* Tabela de Professores */}
        <TableContainer component={Paper}>
          <Table>
            <TableHead>
              <TableRow>
                <TableCell style={{ fontWeight: "bold" }}>ID</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Nome</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>CPF</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Data de Registro</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Horário Entrada</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Horário Saída</TableCell>
                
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

        {/* Modal de Criação/Edição */}
        <Dialog open={open} onClose={handleClose}>
          <DialogTitle>
            {isEditing ? "Editar Professor" : "Criar Novo Professor"}
          </DialogTitle>
          <DialogContent>
            <TextField
              autoFocus
              margin="dense"
              name="nome"
              label="Nome Completo"
              fullWidth
              variant="outlined"
              value={novoProfessor.nome}
              onChange={handleChange}
            />
            <TextField
              margin="dense"
              name="cpf"
              label="CPF"
              fullWidth
              variant="outlined"
              value={novoProfessor.cpf}
              onChange={handleChange}
            />

            <div style={{ display: "flex", gap: "10px", marginTop: "20px" }}>
              {novoProfessor.digitais.map((digital, index) => (
                <Button
                  key={index}
                  variant="outlined"
                  startIcon={<FingerprintIcon />}
                >
                  Dedo {index + 1}
                </Button>
              ))}
              <Button
                variant="outlined"
                color="primary"
                startIcon={<Add />}
                onClick={handleCaptureDigital}
              >
                Adicionar Digital
              </Button>
            </div>
          </DialogContent>
          <DialogActions>
            <Button onClick={handleClose} color="secondary">
              Cancelar
            </Button>
            <Button onClick={handleSaveProfessor} color="primary">
              Salvar
            </Button>
          </DialogActions>
        </Dialog>
      </main>
    </div>
  );
};

export default Professores;
