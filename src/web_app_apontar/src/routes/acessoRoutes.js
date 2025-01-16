import express from 'express';
import {
  getAccessLogs,
  createAccessLog,

} from '../controllers/acessoController.js';

const router = express.Router();

// Rotas CRUD
router.get('/', getAccessLogs);
router.post('/', createAccessLog);


export default router;
