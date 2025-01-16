import express from 'express';
import {
  getVisitante,
  createVisitante,
  updateVisitante,
  deleteVisitante,
} from '../controllers/visitanteController.js';  // Note a extensão .js

const router = express.Router();

router.get('/', getVisitante);
router.post('/', createVisitante);
router.put('/:id', updateVisitante);
router.delete('/:id', deleteVisitante);

export default router;