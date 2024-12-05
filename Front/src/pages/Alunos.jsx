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
import "./Alunos.css";

const Alunos = () => {
  const [alunos, setAlunos] = useState([
    {
      id: "#20462",
      nome: "Zé da Manga",
      cpf: "123456788",
      data: "18/02/1098",
      responsavel: "David Deodado",
      contato: "31 99999999",
      tipo: "biometria",
      digitais: [],
    },
    {
      id: "#18933",
      nome: "Blessed",
      cpf: "123456789",
      data: "18/02/1098",
      responsavel: "Maria Souza",
      contato: "31 99999999",
      tipo: "biometria",
      digitais: [],
    },
  ]);

  const [filter, setFilter] = useState(""); // Estado para armazenar o filtro
  const [open, setOpen] = useState(false); // Controle do modal
  const [isEditing, setIsEditing] = useState(false); // Indica se estamos editando um aluno
  const [novoAluno, setNovoAluno] = useState({
    id: "",
    nome: "",
    cpf: "",
    data: "",
    responsavel: "",
    contato: "",
    tipo: "",
    digitais: [],
  });

  // Abrir o modal para criar um novo aluno
  const handleOpen = () => {
    setNovoAluno({
      id: "",
      nome: "",
      cpf: "",
      data: "",
      responsavel: "",
      contato: "",
      tipo: "",
      digitais: [],
    });
    setIsEditing(false);
    setOpen(true);
  };

  // Abrir o modal para editar um aluno existente
  const handleEdit = (aluno) => {
    setNovoAluno(aluno);
    setIsEditing(true);
    setOpen(true);
  };

  // Fechar o modal
  const handleClose = () => setOpen(false);

  // Salvar ou editar aluno
  const handleSaveAluno = () => {
    if (isEditing) {
      setAlunos((prevAlunos) =>
        prevAlunos.map((aluno) =>
          aluno.id === novoAluno.id ? novoAluno : aluno
        )
      );
    } else {
      setAlunos([
        ...alunos,
        { ...novoAluno, id: `#${Math.floor(Math.random() * 100000)}` },
      ]);
    }
    handleClose();
  };

  // Atualizar os campos do formulário
  const handleChange = (e) => {
    const { name, value } = e.target;
    setNovoAluno((prevState) => ({ ...prevState, [name]: value }));
  };

  // Excluir aluno com confirmação
  const handleDelete = (id) => {
    const aluno = alunos.find((aluno) => aluno.id === id);
    const confirmDelete = window.confirm(
      `Tem certeza que deseja excluir o aluno "${aluno.nome}"?`
    );
    if (confirmDelete) {
      setAlunos(alunos.filter((aluno) => aluno.id !== id));
      alert(`Aluno "${aluno.nome}" foi excluído com sucesso!`);
    }
  };

  // Capturar digitais
  const handleCaptureDigital = () => {
    setTimeout(() => {
      const newDigital = `DIG-${Math.floor(100000 + Math.random() * 900000)}`;
      setNovoAluno((prevState) => ({
        ...prevState,
        digitais: [...prevState.digitais, newDigital],
      }));
      alert("Digital capturada com sucesso!");
    }, 2000);
  };

  // Filtrar alunos por nome ou CPF
  const alunosFiltrados = alunos.filter(
    (aluno) =>
      aluno.nome.toLowerCase().startsWith(filter.toLowerCase()) || // Verifica se o nome começa com o texto digitado
      aluno.cpf.startsWith(filter) // Verifica se o CPF começa com o texto digitado
  );

  return (
    <div className="alunos-container">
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
      <main className="main-content-aluno">
        <h1>Gestão de Alunos</h1>

        {/* Campo de Filtro */}
        <TextField
          label="Buscar por nome ou CPF"
          variant="outlined"
          style={{
            marginBottom: "10px",
            width: "80%",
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

        {/* Botão para criar novo aluno */}
        <Button
          variant="contained"
          style={{
            backgroundColor: "#B31419",
            color: "white",
            marginLeft: "83.5%",
            marginBottom: "1%",
          }}
          onClick={handleOpen}
        >
          Criar Novo Aluno
        </Button>

        {/* Tabela de Alunos */}
        <TableContainer component={Paper}>
          <Table>
            <TableHead>
              <TableRow>
                <TableCell style={{ fontWeight: "bold" }}>
                  ID do Aluno
                </TableCell>
                <TableCell style={{ fontWeight: "bold" }}>
                  Nome Completo
                </TableCell>
                <TableCell style={{ fontWeight: "bold" }}>CPF</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>
                  Data Nascimento
                </TableCell>
                <TableCell style={{ fontWeight: "bold" }}>
                  Responsável
                </TableCell>
                <TableCell style={{ fontWeight: "bold" }}>
                  Contato do Responsável
                </TableCell>
                <TableCell style={{ fontWeight: "bold" }}>
                  Tipo Acesso
                </TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Ações</TableCell>
              </TableRow>
            </TableHead>
            <TableBody>
              {alunosFiltrados.map((aluno) => (
                <TableRow key={aluno.id}>
                  <TableCell>{aluno.id}</TableCell>
                  <TableCell>{aluno.nome}</TableCell>
                  <TableCell>{aluno.cpf}</TableCell>
                  <TableCell>{aluno.data}</TableCell>
                  <TableCell>{aluno.responsavel}</TableCell>
                  <TableCell>{aluno.contato}</TableCell>
                  <TableCell>{aluno.tipo}</TableCell>
                  <TableCell>
                    <IconButton
                      color="primary"
                      onClick={() => handleEdit(aluno)}
                    >
                      <Edit />
                    </IconButton>
                    <IconButton
                      color="error"
                      onClick={() => handleDelete(aluno.id)}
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
            {isEditing ? "Editar Aluno" : "Criar Novo Aluno"}
          </DialogTitle>
          <DialogContent>
            <TextField
              autoFocus
              margin="dense"
              name="nome"
              label="Nome Completo"
              fullWidth
              variant="outlined"
              value={novoAluno.nome}
              onChange={handleChange}
            />
            <TextField
              margin="dense"
              name="cpf"
              label="CPF"
              fullWidth
              variant="outlined"
              value={novoAluno.cpf}
              onChange={handleChange}
            />
            <TextField
              margin="dense"
              name="data"
              label="Data Nascimento"
              fullWidth
              variant="outlined"
              value={novoAluno.data}
              onChange={handleChange}
            />
            <TextField
              margin="dense"
              name="responsavel"
              label="Responsável"
              fullWidth
              variant="outlined"
              value={novoAluno.responsavel}
              onChange={handleChange}
            />
            <TextField
              margin="dense"
              name="contato"
              label="Contato"
              fullWidth
              variant="outlined"
              value={novoAluno.contato}
              onChange={handleChange}
            />
            <TextField
              margin="dense"
              name="tipo"
              label="Tipo Acesso"
              fullWidth
              variant="outlined"
              value={novoAluno.tipo}
              onChange={handleChange}
            />

            <div style={{ display: "flex", gap: "10px", marginTop: "20px" }}>
              {novoAluno.digitais.map((digital, index) => (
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
            <Button onClick={handleSaveAluno} color="primary">
              Salvar
            </Button>
          </DialogActions>
        </Dialog>
      </main>
    </div>
  );
};

export default Alunos;
