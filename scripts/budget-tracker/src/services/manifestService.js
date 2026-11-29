import { supabase } from './supabaseClient.js';

//Mostly AI-implemented functions validating and modifying react state to match and interface with database
function fromRow(row) {
  return {
    id: row.cID,
    name: row.cName,
    status: row.cStatus === 'actual' ? 'purchased' : row.cStatus,
    category: row.cCategory,
    quantity: row.cQuantity,
    estUnitPriceCents: row.cEstUnitPriceCents,
    actUnitPriceCents: row.cActUnitPriceCents,
    componentDocURL: row.cDocURL ?? ''
  };
}

function toRow(component) {
  const status = component.status === 'purchased' ? 'actual' : component.status;
  const price = status === 'planned'
    ? component.estUnitPriceCents : component.actUnitPriceCents;
  if (!['planned', 'actual'].includes(status)) throw new Error('Invalid purchase status.');
  if (!component.name?.trim()) throw new Error('Enter a component name.');
  if (!Number.isInteger(component.quantity) || component.quantity < 1) {
    throw new Error('Quantity must be a whole number of at least 1.');
  }
  // Matches the existing database CHECK constraints (> 0).
  if (!Number.isInteger(price) || price <= 0 || price > 2147483647) {
    throw new Error('Unit price must be between $0.01 and $21,474,836.47.');
  }
  return {
    cName: component.name.trim(),
    cStatus: status,
    cCategory: component.category,
    cQuantity: component.quantity,
    cEstUnitPriceCents: component.estUnitPriceCents > 0 ? component.estUnitPriceCents : null,
    cActUnitPriceCents: component.actUnitPriceCents > 0 ? component.actUnitPriceCents : null,
    cDocURL: (component.componentDocURL ?? '').trim()
  };
}

async function requireSignIn() {
  const { data, error } = await supabase.auth.getSession();
  if (error) throw error;
  if (!data.session) throw new Error('Sign in with your approved editor account before saving.');
}

export async function fetchComponents() {
  const { data, error } = await supabase.from('Components').select('*').order('cName');
  if (error) throw error;
  return (data ?? []).map(fromRow);
}

export async function insertComponent(component) {
  await requireSignIn();
  const row = { ...toRow(component), cID: component.id };
  const { data, error } = await supabase.from('Components').insert(row).select('*').single();
  if (error) throw error;
  return fromRow(data);
}

export async function saveComponent(component) {
  await requireSignIn();
  const { data, error } = await supabase.from('Components')
    .update(toRow(component)).eq('cID', component.id).select('*').maybeSingle();
  if (error) throw error;
  if (!data) throw new Error('Nothing was saved. Check your editor permissions or refresh the page.');
  return fromRow(data);
}

export async function saveQuantity(id, previousQuantity, nextQuantity) {
  await requireSignIn();
  if (!Number.isInteger(nextQuantity) || nextQuantity < 1) {
    throw new Error('Quantity must be a whole number of at least 1.');
  }
  // Compare-and-set prevents overwriting another user's quantity change.
  const { data, error } = await supabase.from('Components')
    .update({ cQuantity: nextQuantity })
    .eq('cID', id).eq('cQuantity', previousQuantity).select('*').maybeSingle();
  if (error) throw error;
  if (!data) throw new Error('Quantity was not saved. Refresh to get the latest value and check your editor permissions.');
  return fromRow(data);
}
