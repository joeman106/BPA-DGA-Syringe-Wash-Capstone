import { useState, useRef } from 'react';
import { categories } from '../data/categories.js';
import '../styling/ComponentEditForm.css';
import '../styling/ComponentInputForm.css';

function ComponentEditForm({
    component,
    onSave,
    onCancel
}){
    const [isSaving, setIsSaving] = useState(false);
    const [saveError, setSaveError] = useState('');
    const savingRef = useRef(false);

    const [manifestEntry, setManifestEntry] = useState(
        () => ({... component})
    )

    const [priceInputDollars, setPriceInputDollars] = useState(
        () => (
            (component.status === "planned"
                ? component.estUnitPriceCents
                : component.actUnitPriceCents) / 100
        ).toFixed(2)
    );

    const entryChangeHandler = (event) => {
        const { name, value, type } = event.target;

        setManifestEntry(prev => ({
            ...prev,
            [name]: type === "number"
                ? (value === "" ? "" : Number(value))
                : value
        }));
    };

    const handleSubmit = async (event) => {
    event.preventDefault();
        if (savingRef.current) return;
        setSaveError('');

    const name = manifestEntry.name.trim();
    const quantity = Number(manifestEntry.quantity);
    const price = Number(priceInputDollars);

    // Validate the modified component information
    if (
        !name ||
        !Number.isInteger(quantity) ||
        quantity < 1 ||
        !priceInputDollars.trim() ||
        !Number.isFinite(price) ||
        price <= 0 ||
        !categories.some(cat => cat.id === manifestEntry.category) ||
        !["planned", "purchased"].includes(manifestEntry.status)
    ) {
        setSaveError('Enter valid component information and a price of at least $0.01.');
        return;
    }

    const componentPriceCents = Math.round(price * 100);

    // Construct the updated manifest entry, preserving its ID
    // and any previous estimated or actual pricing information
    const updatedComponent = {
        ...manifestEntry,
        id: component.id,
        name,
        quantity,
        componentDocURL: (manifestEntry.componentDocURL ?? "").trim(),

        estUnitPriceCents:
            manifestEntry.status === "planned"
                ? componentPriceCents
                : manifestEntry.estUnitPriceCents,

        actUnitPriceCents:
            manifestEntry.status === "purchased"
                ? componentPriceCents
                : manifestEntry.actUnitPriceCents
    };

        savingRef.current = true;
        setIsSaving(true);
        try {
            await onSave(updatedComponent);
        } catch (error) {
            setSaveError(error.message ?? 'Could not save changes. Your input has been kept.');
        } finally {
            savingRef.current = false;
            setIsSaving(false);
        }
    };

        return(
        <form className="component-input-form" onSubmit={handleSubmit} aria-busy={isSaving}>
            {saveError && <p role="alert">{saveError}</p>}

           <div className='form-field'>
            <label htmlFor='component-name'>Component Name </label>
            <input disabled={isSaving}
                id="component-name"
                name="name"
                type="text"
                placeholder="e.g Solenoid Valve"
                value={manifestEntry.name}
                onChange={entryChangeHandler}
                required
                />
           </div>

           <div className='form-field'>
                <label htmlFor='component-status'>Planned or Actual Purchase? </label>
                <select disabled={isSaving}
                    id="component-status" 
                    name="status"
                    value={manifestEntry.status}
                    onChange={entryChangeHandler}
                    required
                >
                    <option value="planned">Planned Purchase</option>
                    <option value="purchased">Actual Purchase</option>
                </select>
           </div>

           <div className='form-field'>
                <label htmlFor='component-category'>Component Category? </label>
                <select disabled={isSaving}
                    id="component-category"
                    name="category"
                    value={manifestEntry.category}
                    onChange={entryChangeHandler}
                    required
                >
                    <option value="" disabled>Select a category</option>
                    {categories.map(category => (
                        <option key={category.id} value={category.id}>
                            {category.label}
                        </option>
                    ))}
                </select>
           </div>

            <div className='form-field'>
                <label htmlFor='component-quantity'>Planned/Actual Purchase Quantity </label>
                <input disabled={isSaving}
                    id="component-quantity"
                    name="quantity"
                    type="number"
                    min="1"
                    step="1"
                    value={manifestEntry.quantity}
                    onChange={entryChangeHandler}
                    required
                />
           </div>

            <div className="form-field">
                <label htmlFor="component-price">
                    {manifestEntry.status === "planned"
                        ? "Estimated Unit Price ($)"
                        : "Actual Unit Price ($)"}
                </label>

                <input disabled={isSaving}
                    id="component-price"
                    type="number"
                    min="0.01"
                    step="0.01"
                    value={priceInputDollars}
                    onChange={(e) => setPriceInputDollars(e.target.value)}
                    required
                />
            </div>

            <div className='form-field'>
                <label htmlFor='component-url'>URL/Link to Component Docs (If Available) </label>
                <input disabled={isSaving}
                    id="component-url"
                    name="componentDocURL"
                    type="text"
                    value={manifestEntry.componentDocURL}
                    onChange={entryChangeHandler}
                />
           </div>

            <div className="form-actions">
                <button disabled={isSaving}
                    type="button"
                    className="form-cancel-button"
                    onClick={onCancel}
                >
                    Cancel
                </button>

                <button disabled={isSaving}
                    type="submit"
                    className="form-submit-button"
                >
                    {isSaving ? 'Saving...' : 'Save Changes'}
                </button>
            </div>
        </form>
    );
}

export default ComponentEditForm;