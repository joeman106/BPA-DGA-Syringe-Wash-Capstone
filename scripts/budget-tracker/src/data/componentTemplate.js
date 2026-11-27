//Structure that component data should adhere to, complete with default values

export const componentTemplate = {
    id: "",
    name:"",

    //Planned expenditure vs actual
    status:"planned", 
    category:"",
    quantity: 1,

    //Estimated unit price if planned, otherwise actual unit price
    estUnitPriceCents: 0,
    actUnitPriceCents: 0,

    //If available/relevant, link to documentation surrounding the component
    componentDocURL: ""
};

