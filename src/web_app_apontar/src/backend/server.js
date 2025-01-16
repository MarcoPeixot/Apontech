import express from 'express';
import pessoaRoutes from '../routes/pessoaRoutes.js';
import visitanteRoutes from '../routes/visitanteRoutes.js';
import acessoRoutes from '../routes/acessoRoutes.js';
import presencaRoutes from '../routes/presencaRoutes.js';
import dotenv from 'dotenv';
import cors from 'cors'; // Importe o CORS

dotenv.config();

const app = express();

// Middleware para interpretar JSON
app.use(express.json());

// Middleware CORS
app.use(cors());

// Rotas para o recurso "pessoas"
app.use('/api/pessoas', (req, res, next) => {
  console.log(`Rota chamada: ${req.method} ${req.originalUrl}`);
  next();
}, pessoaRoutes);

// Rotas para o recurso "visitante"
app.use('/api/visitante', (req, res, next) => {
  console.log(`Rota chamada: ${req.method} ${req.originalUrl}`);
  next();
}, visitanteRoutes);

// Rotas para o recurso "acesso"
app.use('/api/acesso', (req, res, next) => {
  console.log(`Rota chamada: ${req.method} ${req.originalUrl}`);
  next();
}, acessoRoutes);

// Rotas para o recurso "acesso"
app.use('/api/presenca', (req, res, next) => {
  console.log(`Rota chamada: ${req.method} ${req.originalUrl}`);
  next();
}, presencaRoutes);

const PORT = process.env.PORT || 3000;

app.listen(PORT, () => {
  console.log(`Servidor backend rodando na porta ${PORT}`);
});
